/* Inverse of hex_digit (00494580), from its code: "0123456789ABCDEF"[value & 15].

   inv_hex_digit: the low nibble a digit comes from (the higher bits are not read: any), or
   -1 for a character that is none of the digits. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char hex_digits_text[] __asm__("s_0123456789ABCDEF_004b5dc0");

int inv_hex_digit(int c)
{
  const char *at = c ? memchr(hex_digits_text, c, 16) : 0;
  return at ? (int)(at - hex_digits_text) : -1;
}
