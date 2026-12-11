/* 00490030. Add the pragma text to the diagnostic context and emit warning 27. */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern _DWORD __cdecl report_diagnostic(int) __asm__("FUN_00490f2c");
int __cdecl ccm_pragma_warning(char *message) __asm__("FUN_00490030");

int __cdecl ccm_pragma_warning(char *message)
{
  lib_strcpy(&diagnostic_message, message);
  return report_diagnostic(27);
}
