# Demonware-OS Makefile
# Cross-compiler for x86_64
CC = x86_64-linux-gnu-gcc
LD = x86_64-linux-gnu-ld
OBJCOPY = x86_64-linux-gnu-objcopy

# Flags
CFLAGS = -ffreestanding -fno-stack-protector -fno-pic -O2 -Wall -Wextra -Iinclude
LDFLAGS = -nostdlib -z max-page-size=0x1000

# Directories
SRCDIR = src
BUILDDIR = build
BOOTDIR = boot

# Files
KERNEL_ELF = $(BUILDDIR)/kernel.elf
KERNEL_BIN = $(BUILDDIR)/kernel.bin
ISO_IMAGE = $(BUILDDIR)/demonware.iso

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.c)
HW_C_SOURCES = $(wildcard kernel/hw/*.c)
ASM_SOURCES = $(wildcard $(SRCDIR)/*.asm)

# Additional source files
EXTRA_SOURCES = src/font.c src/hardware.c
EXTRA_OBJECTS = $(EXTRA_SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)

# Object files
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)
HW_OBJECTS = $(HW_C_SOURCES:kernel/hw/%.c=$(BUILDDIR)/hw_%.o)
ASM_OBJECTS = $(ASM_SOURCES:$(SRCDIR)/%.asm=$(BUILDDIR)/%.o)
OBJECTS += $(HW_OBJECTS) $(ASM_OBJECTS) $(EXTRA_OBJECTS)

.PHONY: all clean run iso

all: $(KERNEL_BIN)

$(KERNEL_BIN): $(KERNEL_ELF)
	$(OBJCOPY) -O binary $< $@

$(KERNEL_ELF): $(OBJECTS) $(BOOTDIR)/linker.ld
	$(LD) $(LDFLAGS) -T $(BOOTDIR)/linker.ld -o $@ $(OBJECTS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/hw_%.o: kernel/hw/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/fs_%.o: kernel/fs/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.asm | $(BUILDDIR)
	nasm -f elf64 $< -o $@

$(BUILDDIR)/setup.o: $(SRCDIR)/setup.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/cli.o: $(SRCDIR)/cli.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/monitor.o: $(SRCDIR)/monitor.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/network.o: $(SRCDIR)/network.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/package.o: $(SRCDIR)/package.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/gui.o: $(SRCDIR)/gui.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/audio.o: $(SRCDIR)/audio.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/usb.o: $(SRCDIR)/usb.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/advanced_fs.o: $(SRCDIR)/advanced_fs.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/multiuser.o: $(SRCDIR)/multiuser.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/virtualization.o: $(SRCDIR)/virtualization.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/steam.o: $(SRCDIR)/steam.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

iso: $(ISO_IMAGE)

$(ISO_IMAGE): $(KERNEL_ELF)
	mkdir -p $(BUILDDIR)/iso/boot/grub
	cp $(KERNEL_ELF) $(BUILDDIR)/iso/boot/
	echo 'set timeout=0' > $(BUILDDIR)/iso/boot/grub/grub.cfg
	echo 'set default=0' >> $(BUILDDIR)/iso/boot/grub/grub.cfg
	echo '' >> $(BUILDDIR)/iso/boot/grub/grub.cfg
	echo 'menuentry "Demonware-OS" {' >> $(BUILDDIR)/iso/boot/grub/grub.cfg
	echo '    multiboot2 /boot/kernel.elf' >> $(BUILDDIR)/iso/boot/grub/grub.cfg
	echo '    boot' >> $(BUILDDIR)/iso/boot/grub/grub.cfg
	echo '}' >> $(BUILDDIR)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO_IMAGE) $(BUILDDIR)/iso 2>/dev/null || \
	grub2-mkrescue -o $(ISO_IMAGE) $(BUILDDIR)/iso

run: $(ISO_IMAGE)
	qemu-system-x86_64 -cdrom $(ISO_IMAGE) -m 512M

debug: $(ISO_IMAGE)
	qemu-system-x86_64 -cdrom $(ISO_IMAGE) -m 512M -s -S

clean:
	rm -rf $(BUILDDIR)
