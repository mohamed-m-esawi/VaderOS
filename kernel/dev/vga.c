#include <dev/vga.h>
#include <cpu/io.h>
#include <lib/string.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xC00B8000

static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
  return (uint16_t) uc | (uint16_t) color << 8;
}

static void terminal_update_cursor(void) {
  uint16_t position = terminal_row * VGA_WIDTH + terminal_column;

  outb(0x3D4, 0x0F);
  outb(0x3D5, position & 0xFF);

  outb(0x3D4, 0x0E);
  outb(0x3D5, (position >> 8) & 0xFF);
}

void terminal_initialize(void) {
  terminal_row = 0;
  terminal_column = 0;
  terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
  for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for(size_t x = 0; x < VGA_WIDTH; x++) {
      const size_t index = y * VGA_WIDTH + x;
      terminal_buffer[index] = vga_entry(' ', terminal_color);
    }
  }
  terminal_update_cursor();
}

void terminal_setcolor(uint8_t color) {
  terminal_color = color;
}

static void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
  const size_t index = y * VGA_WIDTH + x;
  terminal_buffer[index] = vga_entry(c, color);
}

static void terminal_scroll(void) {
  for (size_t y = 1; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      terminal_buffer[(y - 1) * VGA_WIDTH + x] = terminal_buffer[y * VGA_WIDTH + x];
    }
  }

  for (size_t x = 0; x < VGA_WIDTH; x++) {
    terminal_buffer[(VGA_HEIGHT - 1) *VGA_WIDTH + x] = vga_entry(' ', terminal_color);
  }
}

void terminal_putchar(char c) {
  if (c == '\n') {
    terminal_column = 0;
    terminal_row++;
    if (terminal_row >= VGA_HEIGHT) {
      terminal_scroll();
      terminal_row = VGA_HEIGHT - 1;
    }
    terminal_update_cursor();
    return;
  }
  if (c == '\b') {
    if (terminal_column > 0)
      terminal_column--;
    else if (terminal_row > 0) {
      terminal_row--;
      terminal_column = VGA_WIDTH - 1;
    }
    terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
    terminal_update_cursor();
    return;
  }
  terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
  terminal_column++;
  if (terminal_column >= VGA_WIDTH){
    terminal_column = 0;
    terminal_row++;
    if (terminal_row >= VGA_HEIGHT) {
      terminal_scroll();
      terminal_row = VGA_HEIGHT - 1;
    }
  }
  terminal_update_cursor();
}

void terminal_write(const char* data, size_t size) {
  for (size_t i = 0; i < size; i++)
    terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) {
  terminal_write(data, strlen(data));
}

void terminal_write_number(int number) {
  if (number == 0) {
    terminal_putchar('0');
    return;
  }

  char buffer[10];
  int i = 0;

  while (number > 0) {
    buffer[i++] = '0' + (number % 10);
    number /= 10;
  }

  while (i > 0) {
    terminal_putchar(buffer[--i]);
  }
}

/* Print value as 0x followed by 8 hex digits, e.g. 0xC0108123. */
void terminal_write_hex(uint32_t value) {
  const char *digits = "0123456789ABCDEF";

  terminal_writestring("0x");
  for (int shift = 28; shift >= 0; shift -= 4) {
    terminal_putchar(digits[(value >> shift) & 0xF]);
  }
}
