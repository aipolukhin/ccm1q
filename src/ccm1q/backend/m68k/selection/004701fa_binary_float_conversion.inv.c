/* Inverse of binary_float_conversion (004701fa), from its code: -1 for opcodes 76, 77;
   else 0 with float_rules_flag; else 1 for opcodes 72, 74, 75 with a float class (8, 9)
   on either side, 0 for the rest.  So for an opcode and a left class the right classes
   giving a value: all or none, the floats, or all but them. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char float_rules_flag_binary __asm__("DAT_004ac044");

void inv_binary_float_conversion(int opcode, int left_class, int value, InvValueSet *right_classes)
{
  int result_float, result_other, special = opcode == 76 || opcode == 77;
  int converting = !special && !float_rules_flag_binary && (opcode == 72 || opcode == 74 || opcode == 75);
  result_float = special ? -1 : converting;
  result_other = special ? -1 : converting && (left_class == 8 || left_class == 9);
  right_classes->count = 0;
  right_classes->except = result_other == value;
  if ( (result_float == value) != right_classes->except )
    right_classes->value[0] = 8, right_classes->value[1] = 9, right_classes->count = 2;
}
