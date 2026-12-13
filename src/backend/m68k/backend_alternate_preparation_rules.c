/* Return the rule list for alternate preparation. */
#include "compiler_abi.h"
extern char *ccm1q_ref_register_integers_and_pointers_operand_rules_table;
SdsInstructionRule **__cdecl backend_alternate_preparation_rules();

SdsInstructionRule **__cdecl backend_alternate_preparation_rules()
{
  return (SdsInstructionRule **)&ccm1q_ref_register_integers_and_pointers_operand_rules_table;
}
