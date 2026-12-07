# Rogue Trip: Vacation 2012 (US) build
#   make setup   split the ROM files in disk/us into asm/ and linker/
#   make         build every binary and compare it with disk/us
# See README.md for the one-time manual setup (submodules, venv, PsyQ SDK).

BUILD   := build
PY      := .venv/bin/python
CROSS   := mipsel-linux-gnu-
TARGETS := SLUS_006.43 MOVIE.BIN

# per-target: splat name (asm/<name>, src/<name>), linker script, elf, undefined symbol files
SLUS_006.43_NAME := main
SLUS_006.43_LD   := linker/SLUS_006.43.ld
SLUS_006.43_ELF  := $(BUILD)/SLUS_006.43.elf
SLUS_006.43_CFG  := SLUS_006.43
MOVIE.BIN_NAME   := movie
MOVIE.BIN_LD     := linker/MOVIE.ld
MOVIE.BIN_ELF    := $(BUILD)/MOVIE.elf
MOVIE.BIN_CFG    := MOVIE

# PsyQ SDK: not distributed, provide it yourself (see README.md)
PSYQ         ?= include/psyq
PSYQ_CC1     := $(PSYQ)/GNU/CC1PSX.EXE
PSYQ_CC1_MD5 := $(shell cut -d' ' -f1 tools/psyq_cc1psx.md5)
ASPSX_VER    := 2.67
GVAL         := 0
CFLAGS       := -O2

export PYTHON := $(abspath $(PY))

C_FILES := $(shell find src -name '*.c')
S_FILES := $(shell find asm -name '*.s' -not -path '*/nonmatchings/*' -not -path '*/data/*')
O_FILES := $(C_FILES:%.c=$(BUILD)/%.o) $(S_FILES:%.s=$(BUILD)/%.o)

.PHONY: all setup check-psyq check clean
all: check

setup:
	@for t in $(TARGETS); do \
	  test -f disk/us/$$t || { echo "missing disk/us/$$t (see README.md)"; exit 1; }; \
	  echo "splitting $$t"; $(PY) -m splat split config/$$t.yaml || exit 1; \
	done

check-psyq:
	@test -f $(PSYQ_CC1) || { echo "PsyQ not found at '$(PSYQ)' (needs GNU/CC1PSX.EXE). See README.md."; exit 1; }
	@test "$$(md5sum $(PSYQ_CC1) | cut -d' ' -f1)" = "$(PSYQ_CC1_MD5)" || { echo "$(PSYQ_CC1) is not the expected PsyQ version (md5 $(PSYQ_CC1_MD5)). See README.md."; exit 1; }

$(BUILD)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(CROSS)as -EL -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -G0 -o $@ $<

$(BUILD)/src/%.o: src/%.c | check-psyq
	@mkdir -p $(dir $@)
	tools/cc.sh $< $@ $(PSYQ_CC1) $(ASPSX_VER) $(GVAL) -- $(CFLAGS)

define LINK
$($(1)_ELF): $(filter $(BUILD)/asm/$($(1)_NAME)/% $(BUILD)/src/$($(1)_NAME)/%,$(O_FILES)) $($(1)_LD)
	$(CROSS)ld -EL -nostdlib --no-check-sections -Map $$(@:.elf=.map) -T $($(1)_LD) \
	  -T config/$($(1)_CFG).undefined_funcs_auto.txt -T config/$($(1)_CFG).undefined_syms_auto.txt -o $$@
$(BUILD)/$(1): $($(1)_ELF)
	$(CROSS)objcopy -O binary $$< $$@
endef
$(foreach t,$(TARGETS),$(eval $(call LINK,$(t))))

check: $(foreach t,$(TARGETS),$(BUILD)/$(t))
	@for t in $(TARGETS); do \
	  cmp $(BUILD)/$$t disk/us/$$t && echo "$$t: OK" || { echo "$$t: MISMATCH"; exit 1; }; \
	done

clean:
	rm -rf $(BUILD)

-include $(shell find $(BUILD)/src -name '*.d' 2>/dev/null)
