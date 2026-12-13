#include "compiler_abi.h"
extern char float_rules_flag;
int __cdecl float_classes_allowed(int operator_opcode, int left_type_class, int right_type_class);

/* The x86 entry takes the opcode slot even though this test uses only the type classes. */
int __cdecl float_classes_allowed(int operator_opcode, int left_type_class, int right_type_class)
{
  return float_rules_flag || left_type_class != 8 && left_type_class != 9 && right_type_class != 8 && right_type_class != 9;
}
