/* 0048e270 report_error_with_text (READ: an error format with one text: the format and the text printed into diagnostic_message (sprintf), report_diagnostic(9) ("undeclared symbol '%s'", "invalid type for '%s'", "identifier redefined"); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_error_with_text(char *format, int reported_text) __asm__("FUN_0048e270");

char __cdecl report_error_with_text(char *format, int reported_text)
{
  lib_sprintf(&diagnostic_message, format, reported_text);
  return report_diagnostic(9u);
}
