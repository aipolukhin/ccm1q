/* 00494580 hex_digit (READ: "0123456789ABCDEF"[value & 15]) */
#include "ccm1q_raw.h"
extern char str_0123456789abcdef_004b5dc0[] __asm__("s_0123456789ABCDEF_004b5dc0");
int __cdecl hex_digit(char number) __asm__("FUN_00494580");

int __cdecl hex_digit(char number)
{
  return str_0123456789abcdef_004b5dc0[number & 0xF];
}
