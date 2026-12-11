/* 0048f4c1 hex_text (READ: hex_digits(value, 8) without leading zeros (one digit at least)) */
#include "ccm1q_raw.h"
extern char *__cdecl hex_digits(unsigned int a1, int a2) __asm__("FUN_0048f44a");
char *__cdecl hex_text(unsigned int number) __asm__("FUN_0048f4c1");

char *__cdecl hex_text(unsigned int number)
{
  char *digit_at; // [esp+Ch] [ebp-4h]

  for ( digit_at = hex_digits(number, 8); *digit_at == 48; ++digit_at )
    ;
  if ( !*digit_at )
    --digit_at;
  return digit_at;
}
