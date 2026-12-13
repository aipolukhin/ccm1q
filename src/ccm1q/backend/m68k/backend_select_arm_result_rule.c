/* Select the result rule for a conditional arm. The index case can use a separate
 * scratch rule. */
#include "compiler_abi.h"
extern char alternate_result_register_rule;
extern char float_rules_flag;
extern char index_scratch_rule;
extern char register_rule_d0_override;
extern char *result_rule_override;
SdsInstructionRule *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path);

SdsInstructionRule *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  switch ( type_class )
  {
    case 8:
    case 9:
      if ( float_rules_flag )
        return (SdsInstructionRule *)&alternate_result_register_rule;
      break;
    case 11:
    case 21:
      return (SdsInstructionRule *)&index_scratch_rule;
    case 19:
      break;
    default:
      return (SdsInstructionRule *)&register_rule_d0_override;
  }
  *requires_nonregister_path = 1;
  return (SdsInstructionRule *)result_rule_override;
}
