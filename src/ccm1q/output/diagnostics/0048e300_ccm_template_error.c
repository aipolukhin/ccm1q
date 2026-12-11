/* 0048e300. Add the template text to the diagnostic context and issue diagnostic 0x229. */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");

char __cdecl ccm_template_error(char *message)
{
  lib_strcpy(&diagnostic_message, message);
  return report_diagnostic(0x229u);
}
