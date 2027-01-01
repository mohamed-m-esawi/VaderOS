#include <dev/vga.h>
#include <dev/keyboard.h>
#include <cpu/isr.h>
#include <cpu/pic.h>
#include <dev/timer.h>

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
  } else if (frame->vector < 48) {
    /* Hardware IRQ: handle it, then acknowledge it. */
    uint8_t irq = frame->vector - 32;
    if (irq == 0) {
      timer_handle_irq();
    }
    if (irq == 1) {
      keyboard_handle_irq();
    }
    pic_send_eoi(irq);
  }
}
