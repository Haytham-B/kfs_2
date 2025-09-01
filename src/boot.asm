BITS 32

section .multiboot
align 4
    MULTIBOOT_HEADER_MAGIC equ 0x1BADB002
    MULTIBOOT_HEADER_FLAGS equ 0x0
    MULTIBOOT_HEADER_CHECKSUM equ -(MULTIBOOT_HEADER_MAGIC + MULTIBOOT_HEADER_FLAGS)

    dd MULTIBOOT_HEADER_MAGIC
    dd MULTIBOOT_HEADER_FLAGS
    dd MULTIBOOT_HEADER_CHECKSUM

section .text
global _start
extern kmain

_start:
    ; Initialisation de la pile initiale.
    mov esp, stack_top

    ; Appeler la fonction principale du noyau C.
    call kmain

    ; Boucle infinie si kmain retourne.
    cli
.hang:
    hlt
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384  ; Réserve 16KB pour la pile
stack_top: