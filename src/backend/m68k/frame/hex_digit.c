#include "compiler_abi.h"
extern char uppercase_hex_digits[];
int __cdecl hex_digit(char number);

int __cdecl hex_digit(char number)
{
  return uppercase_hex_digits[number & 0xF];
}
