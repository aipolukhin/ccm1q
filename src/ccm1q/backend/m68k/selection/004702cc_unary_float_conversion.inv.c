/* Inverse of unary_float_conversion (004702cc), from its code: 1 for opcode 16 with a
   float class (8, 9) without float_rules_flag, else 0.  So for an opcode the classes
   giving a value: the floats, all but them, or all / none. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char float_rules_flag_unary __asm__("DAT_004ac044");

void inv_unary_float_conversion(int opcode, int value, InvValueSet *classes)
{
  int converting = !float_rules_flag_unary && opcode == 16;
  classes->count = 0;
  classes->except = value == 0;
  if ( converting )
    classes->value[0] = 8, classes->value[1] = 9, classes->count = 2;
}
