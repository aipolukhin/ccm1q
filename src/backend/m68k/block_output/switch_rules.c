#include "compiler_abi.h"

extern char compiler_rule_operand_register_form;
SdsInstructionRule *switch_rules(int selector_class)
{
  (void)selector_class;
  return (SdsInstructionRule *)&compiler_rule_operand_register_form;
}
