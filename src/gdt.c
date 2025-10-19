#include "gdt.h"
#include <stdint.h>

extern void gdt_flush(uintptr_t gdt_ptr_addr);

struct gdt_entry gdt[5];
struct gdt_ptr gdt_ptr;
void init_gdt() {
    gdt_ptr.limit = (sizeof(struct gdt_entry) * 5) - 1;
    gdt_ptr.base = (uintptr_t)&gdt[0];

    // Null segement
    set_gdt_entry(0, 0, 0, 0, 0);

    // Kernel Code segment
    set_gdt_entry(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    // Kernel Data segment
    set_gdt_entry(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    // User Code segment
    set_gdt_entry(3, 0, 0xFFFFFFFF, 0xFA, 0xCF);

    // User Data segment
    set_gdt_entry(4, 0, 0xFFFFFFFF, 0xF2, 0xCF);

    gdt_flush((uintptr_t)&gdt_ptr);
}

void set_gdt_entry(
    int index, 
    uint32_t base, 
    uint32_t limit, 
    uint8_t access, 
    uint8_t flags
) {
    gdt[index].base_low = (base & 0xFFFF);
    gdt[index].base_middle = (base >> 16) & 0xFF;
    gdt[index].base_high = (base >> 24) & 0xFF;

    gdt[index].limit = (limit & 0xFFFF);
    gdt[index].flags = (limit >> 16) & 0x0F;
    gdt[index].flags |= flags & 0xF0;
    gdt[index].access = access;
}

