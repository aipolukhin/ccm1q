#include "compiler_abi.h"

extern SdsInstructionRule *fneg_x_neg_in_place_rule_slot;
extern SdsInstructionRule fneg_x_neg_in_place_rule;
extern SdsInstructionRule *single_float_memory_negation_rule_slot;
void select_fpu_negate_rules(void)
{
  fneg_x_neg_in_place_rule_slot = &fneg_x_neg_in_place_rule;
  single_float_memory_negation_rule_slot = 0;
}
