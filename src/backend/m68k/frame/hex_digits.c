#include "hex_format.h"

extern char hex_overflow;

char *hex_digits(unsigned int number, unsigned int digits)
{
  char *text = format_fixed_hex_digits(number, digits);

  hex_overflow = digits < 2 * sizeof(number) && (number >> (4 * digits)) != 0;
  return text;
}
