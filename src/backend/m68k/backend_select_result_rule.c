/* Choose the result rule for the type class and report whether it requires a
 * nonregister path. */
#include "compiler_abi.h"
#include "instruction_rules.h"

extern char float_rules_flag;
SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  if ( type_class == 8 || type_class == 9 )
  {
    if ( float_rules_flag )
      return &fp0_operand_rule;
  }
  else if ( type_class != 19 )
  {
    return &d0_operand_rule;
  }
  *requires_nonregister_path = 1;
  return result_rule_override_operand_rules[0];
}
