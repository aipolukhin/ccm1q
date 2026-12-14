/* Choose the result rule for the type class and report whether it requires a
 * nonregister path. */
#include "compiler_abi.h"

extern char fp0_operand_rule;
extern char float_rules_flag;
extern char d0_operand_rule;
extern char *result_rule_override_operand_rules;
SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  if ( type_class == 8 || type_class == 9 )
  {
    if ( float_rules_flag )
      return (SdsInstructionRule *)&fp0_operand_rule;
  }
  else if ( type_class != 19 )
  {
    return (SdsInstructionRule *)&d0_operand_rule;
  }
  *requires_nonregister_path = 1;
  return (SdsInstructionRule *)result_rule_override_operand_rules;
}
