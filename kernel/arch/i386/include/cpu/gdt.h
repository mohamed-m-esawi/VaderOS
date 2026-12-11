#ifndef CPU_GDT_H
#define CPU_GDT_H

/* Segment selectors: GDT index * 8. */
#define GDT_KERNEL_CODE 0x08
#define GDT_KERNEL_DATA 0x10

void gdt_init(void);

#endif
