#include "hex_format.h"

extern const char uppercase_hex_digits[];

int hex_digit(unsigned int number)
{
  return uppercase_hex_digits[number & 0xFu];
}
