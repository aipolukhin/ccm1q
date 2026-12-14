#include "compiler_abi.h"

extern SdsInstructionRule *fmove_s_push_rule_slot;
extern SdsInstructionRule fmove_s_push_rule;
extern SdsInstructionRule *fmove_d_push_rule_slot;
extern SdsInstructionRule fmove_d_push_rule;
void select_fpu_push_rules(void)
{
  fmove_s_push_rule_slot = &fmove_s_push_rule;
  fmove_d_push_rule_slot = &fmove_d_push_rule;
}
