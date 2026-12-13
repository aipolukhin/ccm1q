#include "compiler_abi.h"
extern char str_0123456789abcdef[];
int __cdecl hex_digit(char number);

int __cdecl hex_digit(char number)
{
  return str_0123456789abcdef[number & 0xF];
}
