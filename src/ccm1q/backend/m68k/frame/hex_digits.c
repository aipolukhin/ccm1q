#include "compiler_abi.h"
extern unsigned char hex_digits_end[3];
extern unsigned int __cdecl hex_digit(unsigned int);
extern char hex_overflow;
char *__cdecl hex_digits(unsigned int number, int digits);

char *__cdecl hex_digits(unsigned int number, int digits)
{
  char *digit_at;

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
