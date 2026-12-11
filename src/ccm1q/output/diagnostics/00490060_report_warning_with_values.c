/* 00490060 report_warning_with_values (READ: diagnostics: the format with two numbers printed into diagnostic_message (sprintf), report_diagnostic(0x1b): statement's 'unreachable case value: %lu (0x%lX)'. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_warning_with_values(char *format, int first_value, int second_value) __asm__("FUN_00490060");

char __cdecl report_warning_with_values(char *format, int first_value, int second_value)
{
  lib_sprintf(&diagnostic_message, format, first_value, second_value);
  return report_diagnostic(0x1Bu);
}
