/* 00434d44 descriptor_class_code (READ: fcnargtyp/fcnargmrg: 2 + bit 0 + 4 * bit 1 - 2 when no argument count) */
#include "ccm1q_raw.h"
int __cdecl descriptor_class_code(int descriptor_flags) __asm__("FUN_00434d44");

int __cdecl descriptor_class_code(int descriptor_flags)
{
  return (descriptor_flags & 1) + 4 * ((unsigned __int8)(descriptor_flags & 2) >> 1) - 2 * ((descriptor_flags & 0x1FFFC) == 0) + 2;
}
