#include <stdint.h>

#include <cpu/idt.h>

#define IDT_FLAGS_INTERRUPT_GATE 0x8E

struct __attribute__((packed)) idt_entry {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t always0;
  uint8_t flags;
  uint16_t offset_high;
};

struct __attribute__((packed)) idt_ptr {
  uint16_t limit;
  uint32_t base;
};

_Static_assert(sizeof(struct idt_entry) == 8, "idt_entry must be 8 bytes");
_Static_assert(sizeof(struct idt_ptr) == 6, "idt_ptr must be 6 bytes");

static struct idt_entry idt[256];
static struct idt_ptr idtp;

static void idt_set_entry(uint8_t index, uint32_t offset, uint16_t selector, uint8_t flags) {
  idt[index].offset_low = (offset & 0xFFFF);
  idt[index].offset_high = (offset >> 16) & 0xFFFF;
  idt[index].selector = selector;
  idt[index].always0 = 0;
  idt[index].flags = flags;
}

void idt_init(void) {
  idtp.limit = sizeof(idt) - 1;
  idtp.base = (uint32_t)&idt;

  __asm__ volatile ("lidt %0" : : "m"(idtp));
}
