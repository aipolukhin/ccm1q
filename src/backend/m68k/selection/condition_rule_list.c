#include "compiler_abi.h"
#include "instruction_rules.h"

extern SdsInstructionRule *integer_condition_value_rules[];
extern SdsInstructionRule *floating_condition_value_rules[];

SdsInstructionRule **__cdecl condition_rule_list(int condition_code)
{
  if (condition_code >= M68K_CONDITION_FPU_FALSE)
    return floating_condition_value_rules;
  return integer_condition_value_rules;
}
