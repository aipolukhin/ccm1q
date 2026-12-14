#include "compiler_abi.h"
#include "target_profile.h"
#include "instruction_rules.h"

extern SdsInstructionRule *floating_condition_value_rules[];
extern SdsInstructionRule fbcc_byte_condition_value_rule;
extern SdsInstructionRule fbcc_word_condition_value_rule;
extern SdsInstructionRule fbcc_long_condition_value_rule;

void select_fbcc_condition_rules(void)
{
  floating_condition_value_rules[M68K_CONDITION_VALUE_BYTE] = &fbcc_byte_condition_value_rule;
  floating_condition_value_rules[M68K_CONDITION_VALUE_WORD] = &fbcc_word_condition_value_rule;
  floating_condition_value_rules[M68K_CONDITION_VALUE_LONG] = &fbcc_long_condition_value_rule;
}
