#include "compiler_abi.h"

extern SdsInstructionRule *fmul_x_mul_assign_rule_slot;
extern SdsInstructionRule fmul_x_mul_assign_rule;
extern SdsInstructionRule *fmul_s_immediate_mul_assign_rule_slot;
extern SdsInstructionRule fmul_s_immediate_mul_assign_rule;
extern SdsInstructionRule *fmul_s_mul_assign_rule_slot;
extern SdsInstructionRule fmul_s_mul_assign_rule;
extern SdsInstructionRule *fmul_d_mul_assign_rule_slot;
extern SdsInstructionRule fmul_d_mul_assign_rule;
void select_fpu_multiply_rules(void)
{
  fmul_x_mul_assign_rule_slot = &fmul_x_mul_assign_rule;
  fmul_s_immediate_mul_assign_rule_slot = &fmul_s_immediate_mul_assign_rule;
  fmul_s_mul_assign_rule_slot = &fmul_s_mul_assign_rule;
  fmul_d_mul_assign_rule_slot = &fmul_d_mul_assign_rule;
}
