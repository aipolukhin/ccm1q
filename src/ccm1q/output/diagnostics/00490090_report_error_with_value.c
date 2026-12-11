/* 00490090 report_error_with_value (READ: an error with one number or character: the format and the value printed into diagnostic_message (sprintf), report_diagnostic(9) (expect_token's "missing '%c'", the field width limit); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_error_with_value(char *format, int reported_value) __asm__("FUN_00490090");

char __cdecl report_error_with_value(char *format, int reported_value)
{
  lib_sprintf(&diagnostic_message, format, reported_value);
  return report_diagnostic(9u);
}
