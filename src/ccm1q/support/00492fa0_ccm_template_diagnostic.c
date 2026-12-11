/* 00492fa0 ccm_template_diagnostic (READ: sprintf of the message template with one argument into diagnostic_message (DAT_004beaa0), then report_diagnostic(0x229); restored in Phase 9 (fuzz trigger: uninitialized intermediate under speed)) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl ccm_template_diagnostic(char *message_format, int message_argument) __asm__("FUN_00492fa0");

char __cdecl ccm_template_diagnostic(char *message_format, int message_argument)
{
  lib_sprintf(&diagnostic_message, message_format, message_argument);
  return report_diagnostic(0x229u);
}
