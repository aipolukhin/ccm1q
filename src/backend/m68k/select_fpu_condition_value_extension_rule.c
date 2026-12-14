#include "compiler_abi.h"
#include "target_profile.h"
#include "instruction_rules.h"

extern SdsInstructionRule *floating_condition_value_rules[];
extern SdsInstructionRule extended_floating_condition_value_rule;

void select_fpu_condition_value_extension_rule(void)
{
  floating_condition_value_rules[M68K_CONDITION_VALUE_LONG] = &extended_floating_condition_value_rule;
}
