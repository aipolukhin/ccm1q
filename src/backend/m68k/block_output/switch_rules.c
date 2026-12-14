#include "compiler_abi.h"

extern char d0_operand_rule;
SdsInstructionRule *switch_rules(int selector_class)
{
  (void)selector_class;
  return (SdsInstructionRule *)&d0_operand_rule;
}
