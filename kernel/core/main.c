#if defined(__linux__)
#error "You are not using cross-compiler, we will most certainly run into trouble"
#endif

#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

#include <dev/vga.h>
#include <mm/paging.h>

void kernel_main(void) {
    terminal_initialize();
    terminal_writestring("Higher-half kernel is running!\n");
    paging_remove_identity_mapping();
    terminal_writestring("Identity mapping removed!\n");
}
