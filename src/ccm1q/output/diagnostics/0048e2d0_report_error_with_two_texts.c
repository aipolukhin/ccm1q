/* 0048e2d0 report_error_with_two_texts (READ: an error format with two texts: printed into diagnostic_message (sprintf), report_diagnostic(9) ("'%s' has no member '%s'", the assignment conversions); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_error_with_two_texts(char *format, int first_text, int second_text) __asm__("FUN_0048e2d0");

char __cdecl report_error_with_two_texts(char *format, int first_text, int second_text)
{
  lib_sprintf(&diagnostic_message, format, first_text, second_text);
  return report_diagnostic(9u);
}
