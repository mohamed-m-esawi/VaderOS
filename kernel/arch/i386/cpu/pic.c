#include <cpu/io.h>
#include <cpu/pic.h>

#define PIC1_COMMAND 0x20
#define PIC2_COMMAND 0xA0
#define PIC1_DATA 0x21
#define PIC2_DATA 0xA1

#define PIC1_OFFSET 0x20
#define PIC2_OFFSET 0x28

void pic_remap(void) {
  outb(PIC1_COMMAND, 0x11);
  io_wait();
  outb(PIC2_COMMAND, 0x11);
  io_wait();

  /* ICW2: vector offsets. */
  outb(PIC1_DATA, PIC1_OFFSET);
  io_wait();
  outb(PIC2_DATA, PIC2_OFFSET);
  io_wait();

  /* ICW3: slave is on master's IRQ 2 (bitmask / ID). */
  outb(PIC1_DATA, 0x04);
  io_wait();
  outb(PIC2_DATA, 0x02);
  io_wait();

  /* ICW4: 8086 mode. */
  outb(PIC1_DATA, 0x01);
  io_wait();
  outb(PIC2_DATA, 0x01);
  io_wait();

  /* Mask all IRQs until handlers exist. */
  outb(PIC1_DATA, 0xFF);
  outb(PIC2_DATA, 0xFF);
}
