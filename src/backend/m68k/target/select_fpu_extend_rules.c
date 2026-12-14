#include "compiler_abi.h"

extern SdsInstructionRule *fpu_extend_in_place_double_rule_slot;
extern SdsInstructionRule fpu_extend_in_place_double_rule;
extern SdsInstructionRule *fpu_extend_in_place_float_rule_slot;
extern SdsInstructionRule fpu_extend_in_place_float_rule;
void select_fpu_extend_rules(void)
{
  fpu_extend_in_place_double_rule_slot = &fpu_extend_in_place_double_rule;
  fpu_extend_in_place_float_rule_slot = &fpu_extend_in_place_float_rule;
}
