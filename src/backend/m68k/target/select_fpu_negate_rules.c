#include "compiler_abi.h"
extern char *neg_in_place_rules_3;
extern char fneg_x_neg_in_place_rule;
extern char *neg_in_place_rules_4;
void select_fpu_negate_rules();

void select_fpu_negate_rules()
{
  neg_in_place_rules_3 = &fneg_x_neg_in_place_rule;
  neg_in_place_rules_4 = 0;
}
