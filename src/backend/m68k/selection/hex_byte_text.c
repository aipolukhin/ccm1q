#include "compiler_abi.h"
#include "listing_text.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_0x[];
char *hex_byte_text(char *text, int number)
{
  lib_sprintf(text, str_0x, number);
  return text;
}
