/* Inverse of backend_select_arm_result_rule (004705b7), from its switch: classes 8, 9 give
   rule 004a9160 when DAT_004ac044 is set; 11, 21 give 004a90a0; every class but 8, 9, 11,
   19, 21 gives 004a8fe0; 19, and 8, 9 without the flag, give the rule PTR_DAT_004a9658
   points to with *requires_nonregister_path 1 (0 on the other paths). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char arm_rule_004a9160 __asm__("DAT_004a9160");
extern char arm_rule_004a90a0 __asm__("DAT_004a90a0");
extern char arm_rule_004a8fe0 __asm__("DAT_004a8fe0");
extern void *arm_rule_pointer_004a9658 __asm__("PTR_DAT_004a9658");
extern char arm_float_rules_flag_004ac044 __asm__("DAT_004ac044");

void inv_backend_select_arm_result_rule(const void *rule, int requires_nonregister_path, InvValueSet *classes)
{
  static const int floating[] = {8, 9}, pairs[] = {11, 21}, nonregister[] = {8, 9, 19}, others_not[] = {8, 9, 11, 19, 21};
  classes->except = 0, classes->count = 0;
  if ( requires_nonregister_path )
  {
    if ( rule != arm_rule_pointer_004a9658 )
      return;
    if ( arm_float_rules_flag_004ac044 )
      classes->value[classes->count++] = 19;
    else
      memcpy(classes->value, nonregister, sizeof(nonregister)), classes->count = 3;
    return;
  }
  if ( rule == &arm_rule_004a9160 && arm_float_rules_flag_004ac044 )
    memcpy(classes->value, floating, sizeof(floating)), classes->count = 2;
  else if ( rule == &arm_rule_004a90a0 )
    memcpy(classes->value, pairs, sizeof(pairs)), classes->count = 2;
  else if ( rule == &arm_rule_004a8fe0 )
    memcpy(classes->value, others_not, sizeof(others_not)), classes->count = 5, classes->except = 1;
}
