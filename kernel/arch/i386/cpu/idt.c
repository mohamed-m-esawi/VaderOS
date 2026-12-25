#include <stdint.h>

#include <cpu/gdt.h>
#include <cpu/idt.h>

/* Present, ring 0, 32-bit interrupt gate (clears IF on entry). */
#define IDT_FLAGS_INTERRUPT_GATE 0x8E

/* Exceptions 0-31 + IRQs 32-47. */
#define IDT_STUB_COUNT 48

/* Gate descriptor, in hardware field order. */
struct __attribute__((packed)) idt_entry {
  uint16_t offset_low;   /* handler address 0-15 */
  uint16_t selector;     /* code segment to run it in */
  uint8_t always0;
  uint8_t flags;
  uint16_t offset_high;  /* handler address 16-31 */
};

/* Operand of lidt. */
struct __attribute__((packed)) idt_ptr {
  uint16_t limit;  /* table size - 1 */
  uint32_t base;   /* virtual address of the table */
};

_Static_assert(sizeof(struct idt_entry) == 8, "idt_entry must be 8 bytes");
_Static_assert(sizeof(struct idt_ptr) == 6, "idt_ptr must be 6 bytes");

/* One gate per vector; unset gates stay not-present. */
static struct idt_entry idt[256];
static struct idt_ptr idtr;  /* handed to lidt */

/* Stub addresses, defined in isr.s. */
extern uint32_t isr_stub_table[IDT_STUB_COUNT];

static void idt_set_entry(uint8_t index, uint32_t offset, uint16_t selector, uint8_t flags) {
  idt[index].offset_low = offset & 0xFFFF;
  idt[index].offset_high = (offset >> 16) & 0xFFFF;
  idt[index].selector = selector;
  idt[index].always0 = 0;
  idt[index].flags = flags;
}

void idt_init(void) {
  for (int i = 0; i < IDT_STUB_COUNT; i++) {
    idt_set_entry(i, isr_stub_table[i], GDT_KERNEL_CODE, IDT_FLAGS_INTERRUPT_GATE);
  }

  idtr.limit = sizeof(idt) - 1;
  idtr.base = (uint32_t)&idt;

  /* "memory": the CPU reads idt[] too, so all writes must happen first. */
  __asm__ volatile ("lidt %0" : : "m"(idtr) : "memory");
}
