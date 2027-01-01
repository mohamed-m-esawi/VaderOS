#include <stdint.h>
#include <cpu/io.h>
#include <dev/timer.h>
#include <cpu/pic.h>

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND 0x43
#define PIT_MODE 0x36  /* channel 0, low then high byte, square wave */
#define PIT_FREQUENCY 1193182  /* input clock in Hz */
#define IRQ0 0

/* volatile: changed by the IRQ handler */
static volatile uint32_t ticks = 0;
static uint32_t tick_rate = 0;

/* hz must be at least 19, or the divisor overflows 16 bits. */
void timer_init(uint32_t hz) {
  if (hz == 0) {
    hz = 1;
  }
  uint16_t divisor = PIT_FREQUENCY / hz;
  if (divisor == 0) {
    divisor = 1;
  }
  if (divisor > 0xFFFF) {
    divisor = 0xFFFF;
  }
  tick_rate = hz;
  outb(PIT_COMMAND, PIT_MODE);
  outb(PIT_CHANNEL0, divisor & 0xFF);
  outb(PIT_CHANNEL0, divisor >> 8);
  pic_unmask(IRQ0);
}

void timer_handle_irq(void) {
  ticks++;
}

uint32_t timer_ticks(void) {
  return ticks;
}

/* Needs interrupts enabled, or hlt never wakes up. */
void timer_sleep(uint32_t ms) {
  uint32_t wait = ms * tick_rate / 1000;
  uint32_t start = timer_ticks();

  while (timer_ticks() - start < wait) {
    __asm__ volatile ("hlt");
  }
}
