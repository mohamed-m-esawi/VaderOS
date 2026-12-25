// Per-vector entry points. Each stub leaves the same frame on the stack:
// [vector] [error code] [EIP] [CS] [EFLAGS], then jumps to isr_common.
.section .text

// The CPU pushed no error code: push a dummy 0.
.macro ISR_NOERR num
.global isr\num
.type isr\num, @function
isr\num:
  push $0
  push $\num
  jmp isr_common
.endm

// The CPU already pushed an error code.
.macro ISR_ERR num
.global isr\num
.type isr\num, @function
isr\num:
  push $\num
  jmp isr_common
.endm

// CPU exceptions 0-31.
ISR_NOERR 0   // divide error
ISR_NOERR 1   // debug
ISR_NOERR 2   // NMI
ISR_NOERR 3   // breakpoint
ISR_NOERR 4   // overflow
ISR_NOERR 5   // bound range exceeded
ISR_NOERR 6   // invalid opcode
ISR_NOERR 7   // device not available
ISR_ERR   8   // double fault
ISR_NOERR 9   // coprocessor segment overrun
ISR_ERR   10  // invalid TSS
ISR_ERR   11  // segment not present
ISR_ERR   12  // stack-segment fault
ISR_ERR   13  // general protection fault
ISR_ERR   14  // page fault
ISR_NOERR 15  // reserved
ISR_NOERR 16  // x87 floating-point
ISR_ERR   17  // alignment check
ISR_NOERR 18  // machine check
ISR_NOERR 19  // SIMD floating-point
ISR_NOERR 20  // virtualization
ISR_ERR   21  // control protection
ISR_NOERR 22  // reserved
ISR_NOERR 23  // reserved
ISR_NOERR 24  // reserved
ISR_NOERR 25  // reserved
ISR_NOERR 26  // reserved
ISR_NOERR 27  // reserved
ISR_NOERR 28  // hypervisor injection
ISR_ERR   29  // VMM communication
ISR_ERR   30  // security
ISR_NOERR 31  // reserved

// Hardware IRQs 0-15, vectors 32-47.
ISR_NOERR 32
ISR_NOERR 33  // keyboard
ISR_NOERR 34
ISR_NOERR 35
ISR_NOERR 36
ISR_NOERR 37
ISR_NOERR 38
ISR_NOERR 39
ISR_NOERR 40
ISR_NOERR 41
ISR_NOERR 42
ISR_NOERR 43
ISR_NOERR 44
ISR_NOERR 45
ISR_NOERR 46
ISR_NOERR 47

// Stub addresses, indexed by vector: idt_init loops over this.
.section .rodata
.align 4
.global isr_stub_table
isr_stub_table:
  .long isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7
  .long isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15
  .long isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23
  .long isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
  .long isr32, isr33, isr34, isr35, isr36, isr37, isr38, isr39
  .long isr40, isr41, isr42, isr43, isr44, isr45, isr46, isr47

.section .text

// Shared path: save registers, call isr_handler(frame), restore, iret.
.global isr_common
.type isr_common, @function
isr_common:
  pusha               // save eax, ecx, edx, ebx, esp, ebp, esi, edi
  cld                 // C expects the direction flag clear

  push %esp           // argument: pointer to the saved frame
  call isr_handler
  add $4, %esp        // drop the argument

  popa
  add $8, %esp        // drop vector and error code
  iret
