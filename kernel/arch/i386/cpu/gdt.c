#include <stdint.h>

#include <cpu/gdt.h>

/* Access bytes: present, ring 0, code/data segment. */
#define GDT_ACCESS_KERNEL_CODE 0x9A  /* executable, readable */
#define GDT_ACCESS_KERNEL_DATA 0x92  /* writable */

/* Flags nibble: 4 KiB granularity, 32-bit. */
#define GDT_FLAGS_32BIT_4K     0xC

/* Segment descriptor, in hardware field order. */
struct __attribute__((packed)) gdt_entry {
  uint16_t limit_low;   /* limit 0-15 */
  uint16_t base_low;    /* base 0-15 */
  uint8_t base_middle;  /* base 16-23 */
  uint8_t access;
  uint8_t granularity;  /* flags (high nibble), limit 16-19 (low nibble) */
  uint8_t base_high;    /* base 24-31 */
};

/* Operand of lgdt. */
struct __attribute__((packed)) gdt_ptr {
  uint16_t limit;  /* table size - 1 */
  uint32_t base;   /* virtual address of the table */
};

_Static_assert(sizeof(struct gdt_entry) == 8, "gdt_entry must be 8 bytes");
_Static_assert(sizeof(struct gdt_ptr) == 6, "gdt_ptr must be 6 bytes");

/* 0: null, 1: kernel code (0x08), 2: kernel data (0x10). */
static struct gdt_entry gdt[3];
static struct gdt_ptr gdtr;  /* handed to lgdt */

extern void gdt_flush(struct gdt_ptr *gdtr);

/* flags is a bare nibble, e.g. 0xC. */
static void gdt_set_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
  gdt[index].limit_low = limit & 0xFFFF;
  gdt[index].base_low = base & 0xFFFF;
  gdt[index].base_middle = (base >> 16) & 0xFF;
  gdt[index].base_high = (base >> 24) & 0xFF;
  gdt[index].access = access;
  gdt[index].granularity = ((limit >> 16) & 0x0F) | (flags << 4);
}

/* Flat model: every segment covers all 4 GiB from address 0. */
void gdt_init(void) {
  gdt_set_entry(0, 0, 0, 0, 0);
  gdt_set_entry(1, 0, 0xFFFFF, GDT_ACCESS_KERNEL_CODE, GDT_FLAGS_32BIT_4K);
  gdt_set_entry(2, 0, 0xFFFFF, GDT_ACCESS_KERNEL_DATA, GDT_FLAGS_32BIT_4K);

  /* Paging is on, so &gdt is already the linear address lgdt wants. */
  gdtr.limit = sizeof(gdt) - 1;
  gdtr.base = (uint32_t)&gdt;

  gdt_flush(&gdtr);
}
