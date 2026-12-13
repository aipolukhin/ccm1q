/* Return the rule list for condition preparation. */
#include "compiler_abi.h"

extern char *register_integers_and_pointers_operand_rules_table;
SdsInstructionRule **backend_condition_preparation_rules(void)
{
  return (SdsInstructionRule **)&register_integers_and_pointers_operand_rules_table;
}
