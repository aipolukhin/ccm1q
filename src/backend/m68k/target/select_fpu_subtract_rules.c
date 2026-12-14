#include "compiler_abi.h"

extern SdsInstructionRule *fsub_x_sub_assign_rule_slot;
extern SdsInstructionRule fsub_x_sub_assign_rule;
extern SdsInstructionRule *fsub_s_immediate_sub_assign_rule_slot;
extern SdsInstructionRule fsub_s_immediate_sub_assign_rule;
extern SdsInstructionRule *fsub_s_sub_assign_rule_slot;
extern SdsInstructionRule fsub_s_sub_assign_rule;
extern SdsInstructionRule *fsub_d_sub_assign_rule_slot;
extern SdsInstructionRule fsub_d_sub_assign_rule;
void select_fpu_subtract_rules(void)
{
  fsub_x_sub_assign_rule_slot = &fsub_x_sub_assign_rule;
  fsub_s_immediate_sub_assign_rule_slot = &fsub_s_immediate_sub_assign_rule;
  fsub_s_sub_assign_rule_slot = &fsub_s_sub_assign_rule;
  fsub_d_sub_assign_rule_slot = &fsub_d_sub_assign_rule;
}
