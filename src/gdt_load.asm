BITS 32

global gdt_load ; Rendre cette fonction visible pour le C

; Constantes pour nos sélecteurs de segment (Index * 8)
KERNEL_CODE_SELECTOR equ 0x08  ; Index 1
KERNEL_DATA_SELECTOR equ 0x10  ; Index 2

gdt_load:
    ; Récupère l'argument (adresse de gdt_pointer) depuis la pile.
    mov eax, [esp + 4]
    
    ; Charge le registre GDTR du CPU.
    lgdt [eax]

    ; Le "Grand Saut" : Rechargement de CS via un saut lointain.
    jmp KERNEL_CODE_SELECTOR:.reload_segments

.reload_segments:
    ; Mise à jour des registres de données et de pile.
    mov ax, KERNEL_DATA_SELECTOR
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; Retour à notre code C.
    ret