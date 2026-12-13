#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_0x[];
char *__cdecl hex_byte_text(char *text, int number);

char *__cdecl hex_byte_text(char *text, int number)
{
  lib_sprintf(text, str_0x, number);
  return text;
}
