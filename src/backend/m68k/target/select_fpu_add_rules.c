#include "compiler_abi.h"

extern SdsInstructionRule *fadd_x_add_assign_rule_slot;
extern SdsInstructionRule fadd_x_add_assign_rule;
extern SdsInstructionRule *fadd_s_immediate_add_assign_rule_slot;
extern SdsInstructionRule fadd_s_immediate_add_assign_rule;
extern SdsInstructionRule *fadd_s_add_assign_rule_slot;
extern SdsInstructionRule fadd_s_add_assign_rule;
extern SdsInstructionRule *fadd_d_add_assign_rule_slot;
extern SdsInstructionRule fadd_d_add_assign_rule;
void select_fpu_add_rules(void)
{
  fadd_x_add_assign_rule_slot = &fadd_x_add_assign_rule;
  fadd_s_immediate_add_assign_rule_slot = &fadd_s_immediate_add_assign_rule;
  fadd_s_add_assign_rule_slot = &fadd_s_add_assign_rule;
  fadd_d_add_assign_rule_slot = &fadd_d_add_assign_rule;
}
