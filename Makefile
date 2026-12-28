# Wave Race 64 (US, Rev A) matching decompilation
#
# The ROM has the main image, one overlay loaded at boot
# (ovl_A95D0), 19 overlays sharing 0x802C5800, and the asset regions between and after them.

BASENAME  = waverace
VERSION  := us
BUILD_DIR = build
BASEROM   = waverace.rev1.z64
TOOLS_DIR = tools
HOST_CC  ?= cc

CROSS    := mips-linux-gnu-
AS        = $(CROSS)as
LD        = $(CROSS)ld
OBJCOPY   = $(CROSS)objcopy
PYTHON    = python3

IDO_CC   := $(shell $(PYTHON) tools/setup_ido.py --cc-path)
CC        = $(IDO_CC)

.DEFAULT_GOAL := default

# GNU make 4 or newer (Homebrew: gmake). Apple's make 3.81 does not know the grouped targets used here.
ifeq ($(firstword $(subst ., ,$(MAKE_VERSION))),3)
$(error GNU make 4 or newer is required; use gmake)
endif

### Sources

ASM_DIRS  := $(shell find asm -type d -not -path "asm/nonmatchings*" 2>/dev/null)
SRC_DIRS  := $(shell find src -type d 2>/dev/null)

S_FILES   := $(foreach dir,$(ASM_DIRS),$(wildcard $(dir)/*.s))
C_FILES   := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
# libultra's hand-written assembly, built with IDO's own assembler
UL_S_FILES := $(wildcard src/libultra/*/*.s)
# the game's own hand-written assembly, built the same way
GAME_S_FILES := $(wildcard src/main/*.s)
# every raw input tools/rom.py extracts from the ROM (linked blobs and .incbin sources)
ASSET_FILES := $(shell $(PYTHON) tools/rom.py list)
BIN_FILES := $(foreach f,$(ASSET_FILES),$(if $(findstring textbin,$(f))$(findstring rodatabin,$(f)),,$(f)))

O_FILES := $(foreach f,$(S_FILES),$(BUILD_DIR)/$(f:.s=.o)) \
           $(foreach f,$(C_FILES),$(BUILD_DIR)/$(f:.c=.o)) \
           $(foreach f,$(UL_S_FILES) $(GAME_S_FILES),$(BUILD_DIR)/$(f:.s=.o)) \
           $(foreach f,$(BIN_FILES),$(BUILD_DIR)/$(f:.bin=.o)) \
           $(BUILD_DIR)/assets/assets_F6090.o $(BUILD_DIR)/assets/assets_1D11D0.o

# The assets: tools/assetgen.py writes assets/c/NAME.c from the ROM and assetdefs/NAME.txt. Each is compiled, linked
# at its segment address, packed (MIO0) if the ROM has it packed, and joined with the others of its region.
ASSET_DEFS  := $(wildcard assetdefs/*.txt)
ASSET_NAMES := $(shell $(PYTHON) tools/assetgen.py names)
ASSET_C     := $(foreach n,$(ASSET_NAMES),assets/c/$(n).c)
# explicit lists, so that make keeps the files between the steps
ASSET_O     := $(foreach n,$(ASSET_NAMES),$(BUILD_DIR)/assets/c/$(n).o)
ASSET_BIN   := $(ASSET_O:.o=.bin)
ASSET_MIO0  := $(ASSET_O:.o=.mio0)

### Flags

OPT_FLAGS = -O2
GFLAG     = -g0
MIPSISET  = -mips2 -32
# The game uses the Fast3D microcode (the RSP text at ROM 0x8CB80), so gbi.h is left at its
# default: neither F3DEX_GBI nor F3DEX_GBI_2 is defined.
DEFINES   = -D_LANGUAGE_C -D_FINALROM -DNDEBUG
INCLUDE_CFLAGS = -I include -I tools/ultralib/include -I tools/ultralib/include/PR
CFLAGS  = -Wab,-r4300_mul -non_shared -G 0 -Xcpluscomm -fullwarn -nostdinc $(GFLAG)
CFLAGS += -woff 624,649,838,712,516,513,596,564,594,709,807,835
CFLAGS += $(DEFINES) $(INCLUDE_CFLAGS)

# libultra 2.0D (ROM header): IDO 5.3 -O1 -mips2 unless libultra_flags.mk says
# otherwise. src/libultra/include holds the headers whose 2.0D form
# differs from tools/ultralib/include, so it comes first.
UL_OPT     = -O1
UL_MIPS    = -mips2 -o32
UL_CFLAGS  = -c -Wab,-r4300_mul -non_shared -G 0 -Xcpluscomm -fullwarn -nostdinc -g0 -woff 516,649,838,712
UL_DEFINES = -D_MIPS_SZLONG=32 -D_FINALROM -DNDEBUG -DBUILD_VERSION=VERSION_D '-DBUILD_VERSION_STRING="2.0D"'
UL_INCLUDE = -I src/libultra/include -I tools/ultralib/include -I tools/ultralib/include/compiler/ido \
             -I tools/ultralib/include/PR
UL_POST    = true
-include libultra_flags.mk
# The 64-bit objects are built -mips3. GNU ld refuses an ARCH_3 object in a 32-bit link, so the
# ELF header's architecture field is set to MIPS II afterwards (instruction words untouched).
UL_ARCH2   = $(PYTHON) -c "import struct,sys;p=sys.argv[1];d=bytearray(open(p,'rb').read());d[0x24:0x28]=struct.pack('>I',(struct.unpack('>I',d[0x24:0x28])[0]&0x0FFFFFFF)|0x10000000);open(p,'wb').write(d)" $@
$(BUILD_DIR)/src/libultra/libc/ll.o $(BUILD_DIR)/src/libultra/os/exceptasm.o: UL_MIPS := -mips3 -32
$(BUILD_DIR)/src/libultra/libc/ll.o $(BUILD_DIR)/src/libultra/os/exceptasm.o: UL_POST = $(UL_ARCH2)

ASFLAGS   = -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include

TARGET    = $(BUILD_DIR)/$(BASENAME).$(VERSION)
LD_SCRIPT = $(BASENAME).ld
SYM_SCRIPTS = hardware_regs.ld undefined_syms.txt overlay_funcs.txt \
              segments.ld assets/c/symbols.ld
LD_FLAGS  = -T buffers.ld -T $(LD_SCRIPT) $(addprefix -T ,$(SYM_SCRIPTS))
LD_FLAGS += -Map $(TARGET).map --no-check-sections

### Targets

default: verify

verify: $(TARGET).z64
	@$(PYTHON) tools/rom.py verify

tools: setup-ido $(BUILD_DIR)/tools/n64crc

setup-ido:
	@$(PYTHON) tools/setup_ido.py

$(ASSET_FILES) &:
	@$(PYTHON) tools/rom.py extract

$(O_FILES): | $(ASSET_FILES)

clean:
	rm -rf $(BUILD_DIR)

distclean: clean
	rm -rf assets

### Recipes

$(BUILD_DIR)/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	@$(AS) $(ASFLAGS) -o $@ $<

$(ASSET_C) assets/c/symbols.ld &: $(ASSET_DEFS) tools/assetgen.py tools/assettrace.py
	@$(PYTHON) tools/assetgen.py c

$(ASSET_O): $(BUILD_DIR)/assets/c/%.o: assets/c/%.c include/assetgfx.h include/assetdata.h | setup-ido
	@mkdir -p $(dir $@)
	@$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(MIPSISET) -o $@ $<

$(ASSET_BIN): $(BUILD_DIR)/assets/c/%.bin: $(BUILD_DIR)/assets/c/%.o assets/c/symbols.ld tools/asset.ld
	@$(LD) -EB --defsym=ASSET_BASE=$$(cat assets/c/$*.base) -T tools/asset.ld -T assets/c/symbols.ld -o $(@:.bin=.elf) $<
	@$(OBJCOPY) -O binary -j .data $(@:.bin=.elf) $@.pad
	@head -c $$(cat assets/c/$*.size) $@.pad > $@ && rm $@.pad

$(ASSET_MIO0): $(BUILD_DIR)/assets/c/%.mio0: $(BUILD_DIR)/assets/c/%.bin $(BUILD_DIR)/tools/mio0
	@$(BUILD_DIR)/tools/mio0 $< $@

$(BUILD_DIR)/assets/assets_F6090.bin $(BUILD_DIR)/assets/assets_1D11D0.bin: $(BUILD_DIR)/assets/assets_%.bin: $(ASSET_MIO0)
	@$(PYTHON) tools/assetgen.py pack $* $@

$(BUILD_DIR)/assets/assets_%.o: $(BUILD_DIR)/assets/assets_%.bin
	@$(OBJCOPY) -I binary -O elf32-tradbigmips -B mips --rename-section .data=.data $< $@

# every asset file against the ROM, with the name of the first piece that differs
asset-check: $(ASSET_MIO0)
	@$(PYTHON) tools/assetgen.py check

$(BUILD_DIR)/tools/mio0: $(TOOLS_DIR)/mio0.c
	@mkdir -p $(dir $@)
	@$(HOST_CC) -O2 -o $@ $<

$(BUILD_DIR)/assets/%.o: assets/%.bin
	@mkdir -p $(dir $@)
	@$(OBJCOPY) -I binary -O elf32-tradbigmips -B mips --rename-section .data=.data $< $@

$(BUILD_DIR)/src/libultra/%.o: src/libultra/%.c | setup-ido
	@mkdir -p $(dir $@)
	@$(CC) $(UL_CFLAGS) $(UL_MIPS) -D_LANGUAGE_C $(UL_DEFINES) $(UL_OPT) -I $(dir $<) $(UL_INCLUDE) -o $@ $<
	@$(UL_POST)

# IDO's assembler adds a .options section GNU ld rejects; it holds no code or data
$(BUILD_DIR)/src/libultra/%.o: src/libultra/%.s | setup-ido
	@mkdir -p $(dir $@)
	@$(CC) $(UL_CFLAGS) $(UL_MIPS) -D_LANGUAGE_ASSEMBLY $(UL_DEFINES) $(UL_OPT) -I $(dir $<) $(UL_INCLUDE) -o $@ $<
	@$(UL_POST)
	@$(OBJCOPY) --remove-section .options $@

# main/6F530.s matches at -O2: the branch-likely delay slots are the assembler's own scheduling
$(BUILD_DIR)/src/main/%.o: src/main/%.s | setup-ido
	@mkdir -p $(dir $@)
	@$(CC) $(UL_CFLAGS) $(MIPSISET) -D_LANGUAGE_ASSEMBLY $(UL_DEFINES) $(OPT_FLAGS) $(UL_INCLUDE) -o $@ $<
	@$(OBJCOPY) --remove-section .options $@

$(BUILD_DIR)/src/%.o: src/%.c | setup-ido
	@mkdir -p $(dir $@)
	@$(CC) -c $(CFLAGS) $(OPT_FLAGS) $(MIPSISET) -o $@ $<

# The audio files have their string literals in .data; this flag puts them there. Float literals and jump
# tables stay in .rodata.
AUDIO_C := 6F5D0 71AF0 734B0 74D80 76630 77080 79B70 7F440
$(foreach f,$(AUDIO_C),$(BUILD_DIR)/src/main/$(f).o): CFLAGS += -use_readwrite_const

# every C object is rebuilt when a header changes (IDO writes no dependency files)
$(foreach f,$(C_FILES),$(eval $(BUILD_DIR)/$(f:.c=.o): $(wildcard include/*.h)))
$(foreach f,$(filter src/libultra/%,$(C_FILES:.c=.o) $(UL_S_FILES:.s=.o)),$(eval $(BUILD_DIR)/$(f): $(wildcard src/libultra/*/*.h src/libultra/include/*/*.h)))

$(TARGET).elf: $(O_FILES) buffers.ld $(LD_SCRIPT) $(SYM_SCRIPTS)
	@$(LD) $(LD_FLAGS) -o $@

$(TARGET).bin: $(TARGET).elf
	@$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/tools/n64crc: $(TOOLS_DIR)/n64crc.c
	@mkdir -p $(dir $@)
	@$(HOST_CC) -O2 -o $@ $<

$(TARGET).z64: $(TARGET).bin $(BUILD_DIR)/tools/n64crc
	@cp $< $@
	@$(BUILD_DIR)/tools/n64crc $@ > /dev/null

.PHONY: asset-check default verify tools setup-ido clean distclean
