#include <dev/vga.h>
#include <cpu/isr.h>

/* Names of CPU exceptions 0-31. */
static const char *exception_names[32] = {
  "Divide error", "Debug", "NMI", "Breakpoint",
  "Overflow", "Bound range exceeded", "Invalid opcode", "Device not available",
  "Double fault", "Coprocessor segment overrun", "Invalid TSS", "Segment not present",
  "Stack-segment fault", "General protection fault", "Page fault", "Reserved",
  "x87 floating-point", "Alignment check", "Machine check", "SIMD floating-point",
  "Virtualization", "Control protection", "Reserved", "Reserved",
  "Reserved", "Reserved", "Reserved", "Reserved",
  "Hypervisor injection", "VMM communication", "Security", "Reserved",
};

/* Called from isr_common with a pointer to the saved frame. */
void isr_handler(struct isr_frame *frame) {
  if (frame->vector < 32) {
    /* CPU exception: we can't recover yet, so report it and stop. */
    terminal_writestring("\nEXCEPTION ");
    terminal_write_number(frame->vector);
    terminal_writestring(": ");
    terminal_writestring(exception_names[frame->vector]);
    terminal_writestring("\n  err=");
    terminal_write_hex(frame->err_code);
    terminal_writestring("  eip=");
    terminal_write_hex(frame->eip);
    terminal_putchar('\n');

    for (;;) {
      __asm__ volatile ("cli; hlt");
    }
  }
}
