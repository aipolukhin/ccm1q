/* 004701fa binary_float_conversion (READ: crunch: -1 for opcodes 76/77, else 1 for 72/74/75 with a float class (without DAT_004ac044)) */
#include "ccm1q_raw.h"
extern char float_rules_flag __asm__("DAT_004ac044");
int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class) __asm__("FUN_004701fa");

int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class)
{
  BOOL has_float; // [esp+Ch] [ebp-4h]

  if ( opcode == 76 || opcode == 77 )
    return -1;
  if ( float_rules_flag )
    return 0;
  has_float = left_type_class == 8 || left_type_class == 9 || right_type_class == 8 || right_type_class == 9;
  return (opcode == 72 || opcode == 74 || opcode == 75) && has_float;
}
