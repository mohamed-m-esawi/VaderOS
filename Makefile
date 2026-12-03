# --- Toolchain --------------------------------------------------------------

CROSS ?= i686-elf-
CC    := $(CROSS)gcc
AS    := $(CROSS)as
QEMU  ?= qemu-system-i386

# --- Paths ------------------------------------------------------------------

ARCH    := i386
SRC     := kernel
ARCHDIR := $(SRC)/arch/$(ARCH)
BUILD   := build

KERNEL  := $(BUILD)/vaderos.elf
LINKER  := $(ARCHDIR)/linker.ld

# --- Files ------------------------------------------------------------------

C_SOURCES := $(sort $(shell find $(SRC) -name '*.c'))
S_SOURCES := $(sort $(shell find $(SRC) -name '*.s'))

# kernel/core/main.c -> build/core/main.c.o
OBJECTS := $(patsubst $(SRC)/%,$(BUILD)/%.o,$(C_SOURCES) $(S_SOURCES))
DEPS    := $(OBJECTS:.o=.d)

# --- Flags ------------------------------------------------------------------

WARNINGS  := -Wall -Wextra
FREESTAND := -ffreestanding -nostdlib
# No SSE/MMX/x87: they are not usable at boot
NO_SIMD   := -march=i686 -mgeneral-regs-only
INCLUDES  := -I$(SRC)/include -I$(ARCHDIR)/include
# Write a .d file per object listing the headers it used
DEPFLAGS  := -MMD -MP

CFLAGS  := -std=gnu99 -O2 $(WARNINGS) $(FREESTAND) $(NO_SIMD) $(INCLUDES) $(DEPFLAGS)
LDFLAGS := -T $(LINKER) -O2 $(FREESTAND)

# --- Build ------------------------------------------------------------------

.PHONY: all build run debug clean

all: build

build: $(KERNEL)

$(KERNEL): $(OBJECTS) $(LINKER)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS) -lgcc

$(BUILD)/%.c.o: $(SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.s.o: $(SRC)/%.s
	@mkdir -p $(dir $@)
	$(AS) $< -o $@

# --- Run --------------------------------------------------------------------

run: $(KERNEL)
	$(QEMU) -kernel $(KERNEL)

debug: $(KERNEL)
	$(QEMU) -kernel $(KERNEL) -no-reboot -no-shutdown -d int,cpu_reset -D qemu.log

clean:
	rm -rf $(BUILD) qemu.log

-include $(DEPS)
