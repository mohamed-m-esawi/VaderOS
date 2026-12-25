#ifndef DEV_KEYBOARD_H
#define DEV_KEYBOARD_H

#include <stdint.h>

/*
 * PS/2 scan code set 1, US layout.
 *
 * Values are "make" codes (key pressed). The "break" code (key released)
 * is the same value with bit 7 set: KEY_A | KBD_RELEASE == 0x9E.
 */
#define KBD_RELEASE  0x80
#define KBD_EXTENDED 0xE0   /* prefix byte sent before an extended key */

enum kbd_scancode {
  KEY_ESC         = 0x01,

  /* Number row */
  KEY_1           = 0x02,
  KEY_2           = 0x03,
  KEY_3           = 0x04,
  KEY_4           = 0x05,
  KEY_5           = 0x06,
  KEY_6           = 0x07,
  KEY_7           = 0x08,
  KEY_8           = 0x09,
  KEY_9           = 0x0A,
  KEY_0           = 0x0B,
  KEY_MINUS       = 0x0C,
  KEY_EQUAL       = 0x0D,
  KEY_BACKSPACE   = 0x0E,

  /* Top letter row */
  KEY_TAB         = 0x0F,
  KEY_Q           = 0x10,
  KEY_W           = 0x11,
  KEY_E           = 0x12,
  KEY_R           = 0x13,
  KEY_T           = 0x14,
  KEY_Y           = 0x15,
  KEY_U           = 0x16,
  KEY_I           = 0x17,
  KEY_O           = 0x18,
  KEY_P           = 0x19,
  KEY_LBRACKET    = 0x1A,
  KEY_RBRACKET    = 0x1B,
  KEY_ENTER       = 0x1C,

  /* Home row */
  KEY_LCTRL       = 0x1D,
  KEY_A           = 0x1E,
  KEY_S           = 0x1F,
  KEY_D           = 0x20,
  KEY_F           = 0x21,
  KEY_G           = 0x22,
  KEY_H           = 0x23,
  KEY_J           = 0x24,
  KEY_K           = 0x25,
  KEY_L           = 0x26,
  KEY_SEMICOLON   = 0x27,
  KEY_APOSTROPHE  = 0x28,
  KEY_BACKTICK    = 0x29,

  /* Bottom row */
  KEY_LSHIFT      = 0x2A,
  KEY_BACKSLASH   = 0x2B,
  KEY_Z           = 0x2C,
  KEY_X           = 0x2D,
  KEY_C           = 0x2E,
  KEY_V           = 0x2F,
  KEY_B           = 0x30,
  KEY_N           = 0x31,
  KEY_M           = 0x32,
  KEY_COMMA       = 0x33,
  KEY_PERIOD      = 0x34,
  KEY_SLASH       = 0x35,
  KEY_RSHIFT      = 0x36,

  KEY_KP_ASTERISK = 0x37,
  KEY_LALT        = 0x38,
  KEY_SPACE       = 0x39,
  KEY_CAPSLOCK    = 0x3A,

  /* Function keys */
  KEY_F1          = 0x3B,
  KEY_F2          = 0x3C,
  KEY_F3          = 0x3D,
  KEY_F4          = 0x3E,
  KEY_F5          = 0x3F,
  KEY_F6          = 0x40,
  KEY_F7          = 0x41,
  KEY_F8          = 0x42,
  KEY_F9          = 0x43,
  KEY_F10         = 0x44,

  KEY_NUMLOCK     = 0x45,
  KEY_SCROLLLOCK  = 0x46,

  /* Keypad */
  KEY_KP_7        = 0x47,
  KEY_KP_8        = 0x48,
  KEY_KP_9        = 0x49,
  KEY_KP_MINUS    = 0x4A,
  KEY_KP_4        = 0x4B,
  KEY_KP_5        = 0x4C,
  KEY_KP_6        = 0x4D,
  KEY_KP_PLUS     = 0x4E,
  KEY_KP_1        = 0x4F,
  KEY_KP_2        = 0x50,
  KEY_KP_3        = 0x51,
  KEY_KP_0        = 0x52,
  KEY_KP_PERIOD   = 0x53,

  KEY_F11         = 0x57,
  KEY_F12         = 0x58,
};

/*
 * Extended keys: the keyboard first sends KBD_EXTENDED (0xE0), then one of
 * these. Several share a value with a keypad key above (e.g. Up and KP_8 are
 * both 0x48), so the driver must remember whether 0xE0 came first.
 */
enum kbd_scancode_ext {
  KEY_KP_ENTER    = 0x1C,
  KEY_RCTRL       = 0x1D,
  KEY_KP_SLASH    = 0x35,
  KEY_RALT        = 0x38,
  KEY_HOME        = 0x47,
  KEY_UP          = 0x48,
  KEY_PAGEUP      = 0x49,
  KEY_LEFT        = 0x4B,
  KEY_RIGHT       = 0x4D,
  KEY_END         = 0x4F,
  KEY_DOWN        = 0x50,
  KEY_PAGEDOWN    = 0x51,
  KEY_INSERT      = 0x52,
  KEY_DELETE      = 0x53,
  KEY_LSUPER      = 0x5B,
  KEY_RSUPER      = 0x5C,
  KEY_MENU        = 0x5D,
};

void keyboard_init(void);
char keyboard_scancode_to_ascii(uint8_t scancode);
void keyboard_handle_irq(void);
char keyboard_getchar(void);  /* sleeps until a key is available */

#endif
