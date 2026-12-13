/* Return the rule list for alternate preparation. */
#include "compiler_abi.h"

extern char *compiler_register_integers_and_pointers_operand_rules;
SdsInstructionRule **backend_alternate_preparation_rules(void)
{
  return (SdsInstructionRule **)&compiler_register_integers_and_pointers_operand_rules;
}
