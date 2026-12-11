/* Inverse of set_report_context (00490ee0), from its code: the program name PTR_DAT_004b58d4
   and the report handler DAT_004b58e8 the two given; the environment variable COL looked
   up (environment_value), its value given, DAT_004b58d8 set when it is not none.  So the
   two now are the given ones; a value not none has the flag 1 (none: the flag as before,
   any) (inv_set_report_context_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const void *program_name_report __asm__("PTR_DAT_004b58d4");
extern const void *report_handler_report __asm__("DAT_004b58e8");
extern char columns_set_report __asm__("DAT_004b58d8");
int inv_set_report_context_holds(const void *name, const void *handler, int value)
{
  return program_name_report == name && report_handler_report == handler && (!value || columns_set_report == 1);
}
