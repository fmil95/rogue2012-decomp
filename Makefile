# Rogue Trip: Vacation 2012 (US) build
#   make setup   split the ROM files in disk/us into asm/ and linker/
#   make         build every binary and compare it with disk/us
# See README.md for the one-time manual setup (submodules, venv, PsyQ SDK).

BUILD   := build
PY      := .venv/bin/python
CROSS   := mipsel-linux-gnu-
# Every config/<file>.yaml is a target, built and compared with disk/us/<file>:
# SLUS_006.43 and the <NAME>.BIN overlays.
TARGETS := $(sort $(patsubst config/%.yaml,%,$(wildcard config/*.yaml)))

# per-target: splat name (asm/<name>, src/<name>), linker script, elf, undefined symbol files
SLUS_006.43_NAME := main
SLUS_006.43_LD   := linker/SLUS_006.43.ld
SLUS_006.43_ELF  := $(BUILD)/SLUS_006.43.elf
SLUS_006.43_CFG  := SLUS_006.43
# an overlay NAME.BIN uses asm/name, src/name, linker/NAME.ld, build/NAME.elf, config/NAME.*
lower = $(shell echo '$(1)' | tr 'A-Z' 'a-z')
define OVERLAY_VARS
$(1)_CFG  := $(1:.BIN=)
$(1)_NAME := $(call lower,$(1:.BIN=))
$(1)_LD   := linker/$(1:.BIN=).ld
$(1)_ELF  := $(BUILD)/$(1:.BIN=).elf
endef
$(foreach t,$(filter %.BIN,$(TARGETS)),$(eval $(call OVERLAY_VARS,$(t))))
# SOCAL.BIN is 0x4DE6 bytes: its .data ends on a halfword, and splat only emits whole words,
# so the last 2 (zero) bytes are added back here (--pad-to counts from load offset 0)
SOCAL.BIN_OBJCOPY := --pad-to=0x4DE6
# the zeros at the end of the last CD sector, which are the start of .sbss and .bss
SLUS_006.43_OBJCOPY := -R .text2_bss --pad-to=0xD4800

# PsyQ SDK: not distributed, provide it yourself (see README.md). Everything is built with PsyQ 4.4
# (gcc 2.8.1, SN32 BUILD 4.0.0010), C++ front end
PSYQ44         ?= include/psyq44
PSYQ_CC1PL     := $(PSYQ44)/bin/cc1plpsx.exe
PSYQ_CC1PL_MD5 := $(shell cut -d' ' -f1 tools/psyq44_cc1plpsx.md5)
# Everything the developers wrote is C++ (plain C-style code, see README.md) and was built with
# -fvolatile: every access through a pointer is volatile, so it is reloaded after a store and never
# sits in a delay slot.
CXXFLAGS       := -O2 -fvolatile
# the level overlays: -G0, ASPSX 2.67
ASPSX_VER      := 2.67
GVAL           := 0
# SLUS_006.43: -G8, ASPSX 2.56
MAIN_O         := $(patsubst %.cpp,$(BUILD)/%.o,$(wildcard src/main/*.cpp))
main_o          = $(foreach f,$(1),$(BUILD)/src/main/$(f).o)
# (-fno-builtin: the EXE calls memcpy even to copy 4 bytes)
$(MAIN_O): CXXFLAGS := -O2 -fvolatile -fno-builtin
$(MAIN_O): ASPSX_VER := 2.56
$(MAIN_O): GVAL := 8
# its statics are laid out in .sbss and .bss (see tools/cc.sh); the big ones are 8 byte aligned, 16 in these two
$(MAIN_O): export BSS_ALIGN := 8
$(call main_o,game_main view): export BSS_ALIGN := 16
# the setters in funcs_a were built without -fvolatile (with it, their stores move)
$(call main_o,funcs_a): CXXFLAGS := -O2 -fno-builtin
# -G0: the small variables of the timers are in .data, and these two constants in .rodata
$(call main_o,timer ctors overlay): GVAL := 0
# one original file as far as their jump tables go, so these keep their 8 byte alignment
$(call main_o,engine_a engine_font game_a game_main hud car trails objects particles world game_c debris wheels camera player traps): export KEEP_TABLE_ALIGN := 1

export PYTHON := $(abspath $(PY))

CPP_FILES := $(shell find src -name '*.cpp')
# asm/: splat output; src/: hand-written asm (splat hasm segments), kept as asm and not counted as matched C
S_FILES   := $(shell find asm -name '*.s' -not -path '*/nonmatchings/*') $(shell find src -name '*.s')
O_FILES   := $(CPP_FILES:%.cpp=$(BUILD)/%.o) $(S_FILES:%.s=$(BUILD)/%.o)

.PHONY: all setup check-psyq44 check clean format
all: check

setup:
	@for t in $(TARGETS); do \
	  test -f disk/us/$$t || { echo "missing disk/us/$$t (see README.md)"; exit 1; }; \
	  echo "splitting $$t"; $(PY) -m splat split config/$$t.yaml || exit 1; \
	done
	@# splat leaves out the undefined-symbol files when there is nothing in them; ld needs them
	@for c in $(foreach t,$(TARGETS),$($(t)_CFG)); do \
	  touch config/$$c.undefined_funcs_auto.txt config/$$c.undefined_syms_auto.txt; \
	done

check-psyq44:
	@test -f $(PSYQ_CC1PL) || { echo "PsyQ 4.4 not found at '$(PSYQ44)' (needs bin/cc1plpsx.exe). See README.md."; exit 1; }
	@test "$$(md5sum $(PSYQ_CC1PL) | cut -d' ' -f1)" = "$(PSYQ_CC1PL_MD5)" || { echo "$(PSYQ_CC1PL) is not the expected PsyQ 4.4 version (md5 $(PSYQ_CC1PL_MD5)). See README.md."; exit 1; }

$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(CROSS)as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o $@ $<

$(BUILD)/src/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(CROSS)as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o $@ $<

$(BUILD)/src/%.o: src/%.cpp | check-psyq44
	@mkdir -p $(dir $@)
	tools/cc.sh $< $@ $(PSYQ_CC1PL) $(ASPSX_VER) $(GVAL) -- $(CXXFLAGS)

define LINK
$($(1)_ELF): $(filter $(BUILD)/asm/$($(1)_NAME)/% $(BUILD)/src/$($(1)_NAME)/%,$(O_FILES)) $($(1)_LD) \
  $(wildcard config/$($(1)_CFG).extern_syms.txt)
	$(CROSS)ld -EL -nostdlib --no-check-sections -Map $$(@:.elf=.map) -T $($(1)_LD) \
	  -T config/$($(1)_CFG).undefined_funcs_auto.txt -T config/$($(1)_CFG).undefined_syms_auto.txt \
	  $(addprefix -T ,$(wildcard config/$($(1)_CFG).extern_syms.txt)) -o $$@
$(BUILD)/$(1): $($(1)_ELF)
	$(CROSS)objcopy -O binary $($(1)_OBJCOPY) $$< $$@
endef
$(foreach t,$(TARGETS),$(eval $(call LINK,$(t))))

check: $(foreach t,$(TARGETS),$(BUILD)/$(t))
	@# PsyQ library code in SLUS_006.43 stays asm (config/SLUS_006.43.sdk.tsv)
	@$(PY) tools/check_sdk.py config/SLUS_006.43.sdk.tsv src/main asm/main
	@for t in $(TARGETS); do \
	  cmp $(BUILD)/$$t disk/us/$$t && echo "$$t: OK" || { echo "$$t: MISMATCH"; exit 1; }; \
	done

# Allman braces and indentation for our own sources (.clang-format); it changes no code
format:
	.venv/bin/clang-format -i --style=file $(shell find src -name '*.cpp' -o -name '*.h') include/game.h

clean:
	rm -rf $(BUILD)

-include $(shell find $(BUILD)/src -name '*.d' 2>/dev/null)
