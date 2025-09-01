#include <gdt.h>
#include <screen.h>

#define GDT_ENTRIES 5
static gdt_entry_t gdt[GDT_ENTRIES];
static gdt_ptr_t   gdt_pointer;

extern void gdt_load(uint32_t gdt_ptr_addr);

static void gdt_set_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity) {
    gdt_entry_t* entry = &gdt[index];
    entry->base_low    = (base & 0xFFFF);
    entry->base_middle = (base >> 16) & 0xFF;
    entry->base_high   = (base >> 24) & 0xFF;
    entry->limit_low   = (limit & 0xFFFF);
    entry->limit_high_flags = (limit >> 16) & 0x0F;
    entry->limit_high_flags |= (granularity & 0xF0);
    entry->access_byte = access;
}

void init_gdt() {
    gdt_pointer.limit = (sizeof(gdt_entry_t) * GDT_ENTRIES) - 1;
    gdt_pointer.base  = (uint32_t)&gdt;

    gdt_set_entry(0, 0, 0, 0, 0);                 // Descripteur Nul
    gdt_set_entry(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // Code Noyau (Ring 0)
    gdt_set_entry(2, 0, 0xFFFFFFFF, 0x92, 0xCF); // Données/Pile Noyau (Ring 0)
    gdt_set_entry(3, 0, 0xFFFFFFFF, 0xFA, 0xCF); // Code Utilisateur (Ring 3)
    gdt_set_entry(4, 0, 0xFFFFFFFF, 0xF2, 0xCF); // Données/Pile Utilisateur (Ring 3)

    gdt_load((uint32_t)&gdt_pointer);
}