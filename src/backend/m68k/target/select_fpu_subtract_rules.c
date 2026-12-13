#include "compiler_abi.h"
extern char *sub_assign_rules_27;
extern char fsub_x_sub_assign_rule;
extern char *sub_assign_rules_28;
extern char fsub_s_immediate_sub_assign_rule;
extern int sub_assign_rules_29;
extern char fsub_s_sub_assign_rule;
extern int sub_assign_rules_30;
extern char fsub_d_sub_assign_rule;
void select_fpu_subtract_rules();

void select_fpu_subtract_rules()
{
  sub_assign_rules_27 = &fsub_x_sub_assign_rule;
  sub_assign_rules_28 = &fsub_s_immediate_sub_assign_rule;
  sub_assign_rules_29 = (int)&fsub_s_sub_assign_rule;
  sub_assign_rules_30 = (int)&fsub_d_sub_assign_rule;
}
