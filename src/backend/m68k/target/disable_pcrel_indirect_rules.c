#include "compiler_abi.h"

extern SdsInstructionRule *pc_relative_memory_rule_slot;
extern SdsInstructionRule *adjacent_long_pc_relative_memory_rule_slot;
void disable_pcrel_indirect_rules(void)
{
  pc_relative_memory_rule_slot = 0;
  adjacent_long_pc_relative_memory_rule_slot = 0;
}
