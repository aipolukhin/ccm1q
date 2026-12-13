#include "ccm1q_storage.h"
#include "instruction_rules.h"

extern struct SdsInstructionRule *integer_condition_value_rules[];
extern struct SdsInstructionRule extended_integer_condition_value_rule;

void __stdcall select_condition_value_extension_rule(void)
{
  integer_condition_value_rules[M68K_CONDITION_VALUE_LONG] = &extended_integer_condition_value_rule;
}
