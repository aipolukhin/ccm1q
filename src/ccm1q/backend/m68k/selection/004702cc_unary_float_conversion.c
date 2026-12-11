/* 004702cc unary_float_conversion (READ: crunch: opcode 16 with a float class, without DAT_004ac044) */
#include "ccm1q_raw.h"
extern char float_rules_flag __asm__("DAT_004ac044");
int __cdecl unary_float_conversion(int opcode, int type_class) __asm__("FUN_004702cc");

int __cdecl unary_float_conversion(int opcode, int type_class)
{
  if ( float_rules_flag )
    return 0;
  if ( opcode != 16 )
    return 0;
  return type_class == 8 || type_class == 9;
}
