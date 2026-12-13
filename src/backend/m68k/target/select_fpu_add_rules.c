#include "compiler_abi.h"
extern char *add_assign_rules_27;
extern char fadd_x_add_assign_rule;
extern char *add_assign_rules_28;
extern char fadd_s_immediate_add_assign_rule;
extern int add_assign_rules_29;
extern char fadd_s_add_assign_rule;
extern int add_assign_rules_30;
extern char fadd_d_add_assign_rule;
void select_fpu_add_rules();

void select_fpu_add_rules()
{
  add_assign_rules_27 = &fadd_x_add_assign_rule;
  add_assign_rules_28 = &fadd_s_immediate_add_assign_rule;
  add_assign_rules_29 = (int)&fadd_s_add_assign_rule;
  add_assign_rules_30 = (int)&fadd_d_add_assign_rule;
}
