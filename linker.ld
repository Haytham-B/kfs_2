ENTRY(_start)

SECTIONS
{
    . = 1M; /* Adresse de départ du noyau */

    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.multiboot)   /* En-tête Multiboot en premier */
        *(.text)        /* Code exécutable */
    }

    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)      /* Données en lecture seule */
    }

    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)        /* Données initialisées */
    }

    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)         /* Données non initialisées (ex: la stack) */
    }

    /DISCARD/ :
    {
        *(.eh_frame)
        *(.comment)
    }
}