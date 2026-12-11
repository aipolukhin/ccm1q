/* Inverse of backend_select_result_rule (0047054a), from its code: classes 8, 9 give rule
   004a9160 when DAT_004ac044 is set; every class but 8, 9, 19 gives rule 004a8fe0; class
   19, and 8, 9 without the flag, give the rule PTR_DAT_004a9658 points to with
   *requires_nonregister_path 1 (0 on the other paths). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char rule_004a9160 __asm__("DAT_004a9160");
extern char rule_004a8fe0 __asm__("DAT_004a8fe0");
extern void *rule_pointer_004a9658 __asm__("PTR_DAT_004a9658");
extern char float_rules_flag_004ac044 __asm__("DAT_004ac044");

void inv_backend_select_result_rule(const void *rule, int requires_nonregister_path, InvValueSet *classes)
{
  static const int floating[] = {8, 9}, nonregister[] = {8, 9, 19}, others_not[] = {8, 9, 19};
  classes->except = 0, classes->count = 0;
  if ( requires_nonregister_path )
  {
    if ( rule != rule_pointer_004a9658 )
      return;
    if ( float_rules_flag_004ac044 )
      classes->value[classes->count++] = 19;
    else
      memcpy(classes->value, nonregister, sizeof(nonregister)), classes->count = 3;
    return;
  }
  if ( rule == &rule_004a9160 && float_rules_flag_004ac044 )
    memcpy(classes->value, floating, sizeof(floating)), classes->count = 2;
  else if ( rule == &rule_004a8fe0 )
    memcpy(classes->value, others_not, sizeof(others_not)), classes->count = 3, classes->except = 1;
}
