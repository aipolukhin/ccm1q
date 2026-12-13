/* Select the result rule for a conditional arm. The index case can use a separate
 * scratch rule. */
#include "compiler_abi.h"

extern char compiler_rule_register_supplementary_forms_choice_17;
extern char float_rules_flag;
extern char compiler_rule_operand_register_form_9;
extern char compiler_rule_operand_register_form;
extern char *result_rule_override_operand_rules;
SdsInstructionRule *backend_select_arm_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  switch ( type_class )
  {
    case 8:
    case 9:
      if ( float_rules_flag )
        return (SdsInstructionRule *)&compiler_rule_register_supplementary_forms_choice_17;
      break;
    case 11:
    case 21:
      return (SdsInstructionRule *)&compiler_rule_operand_register_form_9;
    case 19:
      break;
    default:
      return (SdsInstructionRule *)&compiler_rule_operand_register_form;
  }
  *requires_nonregister_path = 1;
  return (SdsInstructionRule *)result_rule_override_operand_rules;
}
