#include "compiler_abi.h"
extern char *mul_assign_rules_4;
extern char fmul_x_mul_assign_rule;
extern char *mul_assign_rules_5;
extern char fmul_s_immediate_mul_assign_rule;
extern int mul_assign_rules_6;
extern char fmul_s_mul_assign_rule;
extern int mul_assign_rules_7;
extern char fmul_d_mul_assign_rule;
void select_fpu_multiply_rules();

void select_fpu_multiply_rules()
{
  mul_assign_rules_4 = &fmul_x_mul_assign_rule;
  mul_assign_rules_5 = &fmul_s_immediate_mul_assign_rule;
  mul_assign_rules_6 = (int)&fmul_s_mul_assign_rule;
  mul_assign_rules_7 = (int)&fmul_d_mul_assign_rule;
}
