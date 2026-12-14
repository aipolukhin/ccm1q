/* Select the result rule for a conditional arm. The index case can use a separate
 * scratch rule. */
#include "compiler_abi.h"

extern char fp0_operand_rule;
extern char float_rules_flag;
extern char a0_operand_rule;
extern char d0_operand_rule;
extern char *result_rule_override_operand_rules;
SdsInstructionRule *backend_select_arm_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  switch ( type_class )
  {
    case 8:
    case 9:
      if ( float_rules_flag )
        return (SdsInstructionRule *)&fp0_operand_rule;
      break;
    case 11:
    case 21:
      return (SdsInstructionRule *)&a0_operand_rule;
    case 19:
      break;
    default:
      return (SdsInstructionRule *)&d0_operand_rule;
  }
  *requires_nonregister_path = 1;
  return (SdsInstructionRule *)result_rule_override_operand_rules;
}
