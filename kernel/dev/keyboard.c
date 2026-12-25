#include <dev/keyboard.h>
#include <cpu/io.h>
#include <cpu/pic.h>
#include <stdbool.h>

#define KBD_DATA_PORT 0x60
#define KBD_STATUS_PORT 0x64
#define KBD_STATUS_OUTPUT_FULL 0x01
#define KBD_BUFFER_SIZE 256

/* Ring buffer: the IRQ writes at head, keyboard_getchar reads at tail. */
static char buffer[KBD_BUFFER_SIZE];
static volatile uint32_t head = 0;
static volatile uint32_t tail = 0;

static bool shift_held = false;
static bool extended = false; /* previous byte was KBD_EXTENDED (0xE0) */

/* Scan code set 1, US layout. Index = key (make code). Unlisted keys are 0. */
static const char scancode_ascii[128] = {
  [KEY_1] = '1', [KEY_2] = '2', [KEY_3] = '3', [KEY_4] = '4', [KEY_5] = '5',
  [KEY_6] = '6', [KEY_7] = '7', [KEY_8] = '8', [KEY_9] = '9', [KEY_0] = '0',
  [KEY_MINUS] = '-', [KEY_EQUAL] = '=', [KEY_BACKSPACE] = '\b', [KEY_TAB] = '\t',

  [KEY_Q] = 'q', [KEY_W] = 'w', [KEY_E] = 'e', [KEY_R] = 'r', [KEY_T] = 't',
  [KEY_Y] = 'y', [KEY_U] = 'u', [KEY_I] = 'i', [KEY_O] = 'o', [KEY_P] = 'p',
  [KEY_LBRACKET] = '[', [KEY_RBRACKET] = ']', [KEY_ENTER] = '\n',

  [KEY_A] = 'a', [KEY_S] = 's', [KEY_D] = 'd', [KEY_F] = 'f', [KEY_G] = 'g',
  [KEY_H] = 'h', [KEY_J] = 'j', [KEY_K] = 'k', [KEY_L] = 'l',
  [KEY_SEMICOLON] = ';', [KEY_APOSTROPHE] = '\'', [KEY_BACKTICK] = '`',
  [KEY_BACKSLASH] = '\\',

  [KEY_Z] = 'z', [KEY_X] = 'x', [KEY_C] = 'c', [KEY_V] = 'v', [KEY_B] = 'b',
  [KEY_N] = 'n', [KEY_M] = 'm', [KEY_COMMA] = ',', [KEY_PERIOD] = '.',
  [KEY_SLASH] = '/',

  [KEY_KP_ASTERISK] = '*', [KEY_SPACE] = ' ',
};

/* Same keys with Shift held. */
static const char scancode_ascii_shift[128] = {
  [KEY_1] = '!', [KEY_2] = '@', [KEY_3] = '#', [KEY_4] = '$', [KEY_5] = '%',
  [KEY_6] = '^', [KEY_7] = '&', [KEY_8] = '*', [KEY_9] = '(', [KEY_0] = ')',
  [KEY_MINUS] = '_', [KEY_EQUAL] = '+', [KEY_BACKSPACE] = '\b', [KEY_TAB] = '\t',

  [KEY_Q] = 'Q', [KEY_W] = 'W', [KEY_E] = 'E', [KEY_R] = 'R', [KEY_T] = 'T',
  [KEY_Y] = 'Y', [KEY_U] = 'U', [KEY_I] = 'I', [KEY_O] = 'O', [KEY_P] = 'P',
  [KEY_LBRACKET] = '{', [KEY_RBRACKET] = '}', [KEY_ENTER] = '\n',

  [KEY_A] = 'A', [KEY_S] = 'S', [KEY_D] = 'D', [KEY_F] = 'F', [KEY_G] = 'G',
  [KEY_H] = 'H', [KEY_J] = 'J', [KEY_K] = 'K', [KEY_L] = 'L',
  [KEY_SEMICOLON] = ':', [KEY_APOSTROPHE] = '"', [KEY_BACKTICK] = '~',
  [KEY_BACKSLASH] = '|',

  [KEY_Z] = 'Z', [KEY_X] = 'X', [KEY_C] = 'C', [KEY_V] = 'V', [KEY_B] = 'B',
  [KEY_N] = 'N', [KEY_M] = 'M', [KEY_COMMA] = '<', [KEY_PERIOD] = '>',
  [KEY_SLASH] = '?',

  [KEY_KP_ASTERISK] = '*', [KEY_SPACE] = ' ',
};

void keyboard_init(void) {
  /* Flush stale bytes: a full output buffer would block new IRQs. */
  while (inb(KBD_STATUS_PORT) & KBD_STATUS_OUTPUT_FULL) {
    (void)inb(KBD_DATA_PORT);
  }
  pic_unmask(1);
}

void keyboard_handle_irq(void) {
  /* Must read the byte, or no further IRQs arrive. */
  char c = keyboard_scancode_to_ascii(inb(KBD_DATA_PORT));
  if (c == 0) {
    return;
  }

  uint32_t next = (head + 1) % KBD_BUFFER_SIZE;
  if (next != tail) { /* full: drop the key */
    buffer[head] = c;
    head = next;
  }
}

char keyboard_getchar(void) {
  for (;;) {
    __asm__ volatile ("cli" ::: "memory");
    if (head != tail) {
      char c = buffer[tail];
      tail = (tail + 1) % KBD_BUFFER_SIZE;
      __asm__ volatile ("sti" ::: "memory");
      return c;
    }
    /* sti takes effect after hlt starts, so no key slips in between. */
    __asm__ volatile ("sti; hlt" ::: "memory");
  }
}

char keyboard_scancode_to_ascii(uint8_t scancode) {
  if (scancode == KBD_EXTENDED) {
    extended = true; /* the next byte is an extended key */
    return 0;
  }

  bool released = scancode & KBD_RELEASE; // keep only bit 7 -> non-zero = released
  uint8_t key = scancode & ~KBD_RELEASE; // clear bit 7 -> which key (0x00-0x7F)

  if (extended) {
    extended = false; /* the prefix applies to this byte only */
    if (released)
      return 0;
    if (key == KEY_KP_ENTER)
      return '\n';
    if (key == KEY_KP_SLASH)
      return '/';
    return 0; /* arrows, Home, Delete, ...: no character */
  }

  if (key == KEY_LSHIFT || key == KEY_RSHIFT) {
    shift_held = !released; // pressed -> true, released -> false
    return 0;
  }
  if (released)
    return 0; // any other key let go: nothing to print
  return shift_held ? scancode_ascii_shift[key] : scancode_ascii[key];
}
