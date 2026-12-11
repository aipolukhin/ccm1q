/* Inverse of restore_function_name (004394bb), from its code: current_function_name
   restored from the record's +0x5c text (ccm_restore_diagnostic_text: copied, the text
   released), the value the dialect byte; C++ (opt_50) copies the lookup state by 0042ef6c
   (the inverse returns -1). So the trace (the one restore call, its destination the name, its source
   the record's +0x5c) is a member when so and the value 0 (inv_restore_function_name_member:
   1, or 0); the name before is lost, the copy is the call's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_restore_name __asm__("DAT_004be690");
extern char function_name_restore[] __asm__("DAT_004be4e0");
int inv_restore_function_name_member(const unsigned int *record, int value, const InvDriverCall *calls, int count)
{
  if ( opt_50_restore_name )
    return -1;
  return value == 0 && count == 1 && calls[0].kind == INV_DRIVER_RESTORE_TEXT && calls[0].a == (unsigned int)function_name_restore && calls[0].b == record[23];
}
