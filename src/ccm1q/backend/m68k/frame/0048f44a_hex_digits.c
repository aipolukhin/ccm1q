/* 0048f44a hex_digits (READ: count hex digits of a value into a buffer ending at DAT_004b54c1, DAT_004becb4: digits left over) */
#include "ccm1q_raw.h"
extern _BYTE hex_digits_end[3] __asm__("DAT_004b54c1");
extern _DWORD __cdecl hex_digit(unsigned int) __asm__("FUN_00494580");
extern char hex_overflow __asm__("DAT_004becb4");
char *__cdecl hex_digits(unsigned int number, int digits) __asm__("FUN_0048f44a");

char *__cdecl hex_digits(unsigned int number, int digits)
{
  char *digit_at; // [esp+10h] [ebp-4h]

  digit_at = &hex_digits_end[-1];
  hex_digits_end[-1] = 0;
  while ( digits-- )
  {
    *--digit_at = hex_digit(number);
    number >>= 4;
  }
  hex_overflow = number != 0;
  return digit_at;
}
