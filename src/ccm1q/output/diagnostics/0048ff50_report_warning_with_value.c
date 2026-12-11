/* 0048ff50 report_warning_with_value (READ: diagnostics: the format with one number printed into diagnostic_message (sprintf), report_diagnostic(0x12): ccm1q_construct_81_82's 'shift amount should be between 0 and %d'. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_warning_with_value(char *format, int reported_value) __asm__("FUN_0048ff50");

char __cdecl report_warning_with_value(char *format, int reported_value)
{
  lib_sprintf(&diagnostic_message, format, reported_value);
  return report_diagnostic(0x12u);
}
