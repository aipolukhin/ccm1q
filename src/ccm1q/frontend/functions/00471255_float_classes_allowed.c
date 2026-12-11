/* 00471255 float_classes_allowed (READ: true when float_rules_flag is set or neither class argument (2nd, 3rd) is 8 or 9) */
#include "ccm1q_raw.h"
extern char float_rules_flag __asm__("DAT_004ac044");
BOOL __cdecl float_classes_allowed(int operator_opcode, int left_type_class, int right_type_class) __asm__("FUN_00471255");

/* The x86 entry takes the opcode slot even though this test uses only the type classes. */
BOOL __cdecl float_classes_allowed(int operator_opcode, int left_type_class, int right_type_class)
{
  return float_rules_flag || left_type_class != 8 && left_type_class != 9 && right_type_class != 8 && right_type_class != 9;
}
