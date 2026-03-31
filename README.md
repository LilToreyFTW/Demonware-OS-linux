# Demonware-OS

A minimal hobby operating system built from scratch.

## Features
- Multiboot2 compliant kernel
- VGA text mode output
- Cross-compiled for x86_64
- Basic kernel initialization

## Building

### Prerequisites
- GCC cross-compiler for x86_64-linux-gnu
- NASM assembler
- GRUB tools (grub-mkrescue)
- QEMU emulator
- xorriso

### Build Commands
```bash
# Build the kernel
make

# Create bootable ISO
make iso

# Run in QEMU
make run

# Debug with QEMU (gdb)
make debug

# Clean build artifacts
make clean
```

## Project Structure
```
Demonware-OS/
├── src/           # Source files
│   ├── boot.asm   # Boot entry point
│   └── kernel.c   # Main kernel code
├── boot/          # Boot configuration
│   └── linker.ld  # Linker script
├── include/       # Header files
│   └── types.h    # Basic type definitions
├── build/         # Build artifacts
└── Makefile       # Build system
```

## Development
The kernel currently provides:
- VGA text mode display with color support
- Basic printing functions
- Multiboot2 standard compliance
- Stack setup and kernel entry point

## Next Steps
- Add interrupt handling
- Implement memory management
- Add keyboard input
- Create basic shell
- Add file system support
