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

# PsyQ SDK: not distributed, provide it yourself (see README.md). Everything is built with PsyQ 4.4
# (gcc 2.8.1, SN32 BUILD 4.0.0010): its C front end for SLUS_006.43 (src/main/*.c), its C++ front
# end for the level overlays (src/<overlay>/*.cpp)
PSYQ44         ?= include/psyq44
PSYQ_CC1       := $(PSYQ44)/bin/cc1psx.exe
PSYQ_CC1_MD5   := $(shell cut -d' ' -f1 tools/psyq44_cc1psx.md5)
PSYQ_CC1PL     := $(PSYQ44)/bin/cc1plpsx.exe
PSYQ_CC1PL_MD5 := $(shell cut -d' ' -f1 tools/psyq44_cc1plpsx.md5)
# SLUS_006.43: -O2 -G8 with ASPSX 2.56, as found by the Tokatta007 Rogue Trip decomp. The SingleTrac
# code was built with -fvolatile, as TM2-Decomp's units are (every access through a pointer is
# volatile: reloaded after a store, never in a delay slot); main's file was not (the Rogue Trip
# decomp: -fvolatile breaks 801345EC there)
CFLAGS         := -O2 -fvolatile
# without -fvolatile: main's file, and the setters in funcs_a.c (with it, their stores move)
$(BUILD)/src/main/game_main.o $(BUILD)/src/main/funcs_a.o: CFLAGS := -O2
CC_ASPSX       := 2.56
CC_G           := 8
# the level overlays: -fvolatile, -G0, ASPSX 2.67
CXXFLAGS       := -O2 -fvolatile
ASPSX_VER      := 2.67
GVAL           := 0

export PYTHON := $(abspath $(PY))

C_FILES   := $(shell find src -name '*.c')
CPP_FILES := $(shell find src -name '*.cpp')
# asm/: splat output; src/: hand-written asm (splat hasm segments), kept as asm and not counted as matched C
S_FILES   := $(shell find asm -name '*.s' -not -path '*/nonmatchings/*') $(shell find src -name '*.s')
O_FILES   := $(C_FILES:%.c=$(BUILD)/%.o) $(CPP_FILES:%.cpp=$(BUILD)/%.o) $(S_FILES:%.s=$(BUILD)/%.o)

.PHONY: all setup check-psyq check-psyq44 check clean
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

check-psyq:
	@test -f $(PSYQ_CC1) || { echo "PsyQ 4.4 not found at '$(PSYQ44)' (needs bin/cc1psx.exe). See README.md."; exit 1; }
	@test "$$(md5sum $(PSYQ_CC1) | cut -d' ' -f1)" = "$(PSYQ_CC1_MD5)" || { echo "$(PSYQ_CC1) is not the expected PsyQ 4.4 version (md5 $(PSYQ_CC1_MD5)). See README.md."; exit 1; }

check-psyq44:
	@test -f $(PSYQ_CC1PL) || { echo "PsyQ 4.4 not found at '$(PSYQ44)' (needs bin/cc1plpsx.exe). See README.md."; exit 1; }
	@test "$$(md5sum $(PSYQ_CC1PL) | cut -d' ' -f1)" = "$(PSYQ_CC1PL_MD5)" || { echo "$(PSYQ_CC1PL) is not the expected PsyQ 4.4 version (md5 $(PSYQ_CC1PL_MD5)). See README.md."; exit 1; }

$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(CROSS)as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o $@ $<

$(BUILD)/src/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(CROSS)as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o $@ $<

$(BUILD)/src/%.o: src/%.c | check-psyq
	@mkdir -p $(dir $@)
	tools/cc.sh $< $@ $(PSYQ_CC1) $(CC_ASPSX) $(CC_G) -- $(CFLAGS)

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
	@$(PY) tools/check_sdk.py config/SLUS_006.43.sdk.tsv src/main
	@for t in $(TARGETS); do \
	  cmp $(BUILD)/$$t disk/us/$$t && echo "$$t: OK" || { echo "$$t: MISMATCH"; exit 1; }; \
	done

clean:
	rm -rf $(BUILD)

-include $(shell find $(BUILD)/src -name '*.d' 2>/dev/null)
