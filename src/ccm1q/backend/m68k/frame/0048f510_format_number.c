/* 0048f510 format_number (READ: decimal, 0x-hex above 9, signed when asked) */
#include "ccm1q_raw.h"
extern char *__cdecl hex_text(unsigned int a1) __asm__("FUN_0048f4c1");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
char *__cdecl format_number(char *number_at, unsigned int number, int is_signed) __asm__("FUN_0048f510");

char *__cdecl format_number(char *number_at, unsigned int number, int is_signed)
{
  char *digits; // eax

  if ( is_signed && (number & 0x80000000) != 0 )
  {
    *number_at++ = 45;
    number = -number;
  }
  if ( number > 9 )
  {
    *number_at = 48;
    number_at[1] = 120;
    number_at += 2;
  }
  digits = hex_text(number);
  return lib_strcpy(number_at, digits);
}
