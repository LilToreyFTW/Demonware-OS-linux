; Demonware-OS Boot Entry Point
; Multiboot2 compliant entry point

section .multiboot_header
align 8
multiboot_header:
    dd 0xe85250d6               ; Multiboot2 magic number
    dd 0                        ; Architecture 0 (protected mode i386)
    dd multiboot_header_end - multiboot_header ; Header length
    dd 0x100000000 - (0xe85250d6 + 0 + (multiboot_header_end - multiboot_header)) ; Checksum
    
    ; End tag
    dw 0    ; type
    dw 0    ; flags
    dd 8    ; size
multiboot_header_end:

section .text
global _start
extern kmain

_start:
    ; Set up stack
    mov esp, stack_top
    
    ; Simple debug - write to VGA text mode
    mov eax, 0xB8000
    mov word [eax], 0x0741  ; 'A' in white on black
    
    ; Call kernel main function
    call kmain
    
    ; Halt if kernel returns
    cli
.halt:
    hlt
    jmp .halt

section .bss
align 16
stack_bottom:
    resb 16384  ; 16KB stack
stack_top:
