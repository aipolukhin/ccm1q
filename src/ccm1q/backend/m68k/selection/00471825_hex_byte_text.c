/* 00471825 hex_byte_text (READ: sprintf "0x%02.2x") */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_0x_004ad0f0[] __asm__("s_0x%02.2x_004ad0f0");
char *__cdecl hex_byte_text(char *text, int number) __asm__("FUN_00471825");

char *__cdecl hex_byte_text(char *text, int number)
{
  lib_sprintf(text, str_0x_004ad0f0, number);
  return text;
}
