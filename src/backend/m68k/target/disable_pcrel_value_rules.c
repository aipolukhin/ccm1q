#include "compiler_abi.h"

extern SdsInstructionRule *word_or_long_pc_relative_value_rule_slot;
extern SdsInstructionRule *long_pc_relative_value_rule_slot;
void disable_pcrel_value_rules(void)
{
  word_or_long_pc_relative_value_rule_slot = 0;
  long_pc_relative_value_rule_slot = 0;
}
