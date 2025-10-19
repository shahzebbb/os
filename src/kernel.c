
#include <stdint.h>
#include "vga.h"
#include "gdt.h"

void kernel_main(void) {
    clear_screen();
    init_gdt();
    print("Asalam O Aliekum, Dunya!\n");
    while (1);
}
