/* 0048e2a0 ccm_raw_template_message (READ: an error with a plain text: the text copied into diagnostic_message (lib_strcpy), report_diagnostic(9) (an error: counted, printed with the position); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl ccm_raw_template_message(char *message_text) __asm__("FUN_0048e2a0");

char __cdecl ccm_raw_template_message(char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(9u);
}
