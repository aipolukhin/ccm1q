/* Choose the result rule for the type class and report whether it requires a
 * nonregister path. */
#include "compiler_abi.h"
extern char alternate_result_register_rule;
extern char float_rules_flag;
extern char register_rule_d0_override;
extern char *result_rule_override;
SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);

SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path)
{
  *requires_nonregister_path = 0;
  if ( type_class == 8 || type_class == 9 )
  {
    if ( float_rules_flag )
      return (SdsInstructionRule *)&alternate_result_register_rule;
  }
  else if ( type_class != 19 )
  {
    return (SdsInstructionRule *)&register_rule_d0_override;
  }
  *requires_nonregister_path = 1;
  return (SdsInstructionRule *)result_rule_override;
}
