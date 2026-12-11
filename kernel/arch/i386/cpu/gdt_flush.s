// void gdt_flush(struct gdt_ptr *gdtr);
.section .text
.global gdt_flush
.type gdt_flush, @function

gdt_flush:
  mov 4(%esp), %eax  // eax = gdtr (first argument)
  lgdt (%eax)

  // Reload data segments with the kernel data selector.
  mov $0x10, %ax
  mov %ax, %ds
  mov %ax, %es
  mov %ax, %fs
  mov %ax, %gs
  mov %ax, %ss

  // CS can only change via a far jump: load the kernel code selector.
  ljmp $0x08, $.flush

.flush:
  ret

.size gdt_flush, . - gdt_flush
