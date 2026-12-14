#include "compiler_abi.h"

extern SdsInstructionRule *fdiv_x_div_assign_rule_slot;
extern SdsInstructionRule fdiv_x_div_assign_rule;
extern SdsInstructionRule *fdiv_s_immediate_div_assign_rule_slot;
extern SdsInstructionRule fdiv_s_immediate_div_assign_rule;
extern SdsInstructionRule *fdiv_s_div_assign_rule_slot;
extern SdsInstructionRule fdiv_s_div_assign_rule;
extern SdsInstructionRule *fdiv_d_div_assign_rule_slot;
extern SdsInstructionRule fdiv_d_div_assign_rule;
void select_fpu_divide_rules(void)
{
  fdiv_x_div_assign_rule_slot = &fdiv_x_div_assign_rule;
  fdiv_s_immediate_div_assign_rule_slot = &fdiv_s_immediate_div_assign_rule;
  fdiv_s_div_assign_rule_slot = &fdiv_s_div_assign_rule;
  fdiv_d_div_assign_rule_slot = &fdiv_d_div_assign_rule;
}
