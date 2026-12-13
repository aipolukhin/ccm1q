#include "compiler_abi.h"
extern int extend_in_place_rules_14;
extern char fpu_extend_in_place_double_rule;
extern int extend_in_place_rules_15;
extern char fpu_extend_in_place_float_rule;
void select_fpu_extend_rules();

void select_fpu_extend_rules()
{
  extend_in_place_rules_14 = (int)&fpu_extend_in_place_double_rule;
  extend_in_place_rules_15 = (int)&fpu_extend_in_place_float_rule;
}
