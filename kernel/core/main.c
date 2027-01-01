#if defined(__linux__)
#error "You are not using cross-compiler, we will most certainly run into trouble"
#endif

#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

#include <stddef.h>

#include <dev/vga.h>
#include <mm/paging.h>
#include <dev/keyboard.h>
#include <cpu/gdt.h>
#include <cpu/idt.h>
#include <cpu/pic.h>
#include <dev/timer.h>

void kernel_main(void) {
  gdt_init();
  idt_init();
  pic_remap();
  terminal_initialize();
  terminal_writestring("Higher-half kernel is running!\n");
  paging_remove_identity_mapping();
  terminal_writestring("Identity mapping removed!\n");

  keyboard_init();
  timer_init(100);
  __asm__ volatile ("sti");  /* IDT, PIC and handler are ready */

  char line[256];
  size_t len = 0;
  for (;;) {
    char c = keyboard_getchar();
    if (c == '\b') {
      if (len > 0) {
        len--;
        terminal_putchar('\b');
      }
    }
    else if (c == '\n') {
      terminal_putchar('\n');
      line[len] = '\0';
      len = 0;
    }
    else if (len < sizeof(line) - 1) {
      line[len++] = c;
      terminal_putchar(c);
    }
  }
}
