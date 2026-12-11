#ifndef CPU_ISR_H
#define CPU_ISR_H

#include <stdint.h>

/* Stack frame seen by isr_handler, lowest address first. */
struct isr_frame {
  uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;  /* pusha */
  uint32_t vector;    /* pushed by the stub */
  uint32_t err_code;  /* pushed by the CPU, or a dummy 0 */
  uint32_t eip, cs, eflags;  /* pushed by the CPU */
};

_Static_assert(sizeof(struct isr_frame) == 13 * 4, "isr_frame must be 52 bytes");

void isr_handler(struct isr_frame *frame);

#endif
