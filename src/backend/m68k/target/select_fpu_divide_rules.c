#include "compiler_abi.h"
extern char *div_assign_rules_6;
extern char fdiv_x_div_assign_rule;
extern char *div_assign_rules_7;
extern char fdiv_s_immediate_div_assign_rule;
extern int div_assign_rules_8;
extern char fdiv_s_div_assign_rule;
extern int div_assign_rules_9;
extern char fdiv_d_div_assign_rule;
void select_fpu_divide_rules();

void select_fpu_divide_rules()
{
  div_assign_rules_6 = &fdiv_x_div_assign_rule;
  div_assign_rules_7 = &fdiv_s_immediate_div_assign_rule;
  div_assign_rules_8 = (int)&fdiv_s_div_assign_rule;
  div_assign_rules_9 = (int)&fdiv_d_div_assign_rule;
}
