/* 00492590 report_fatal_with_two_values (READ: a fatal error format with two values: printed into diagnostic_message (sprintf), report_diagnostic(0x209) (reserve_register_option's "invalid register '%.*s' in -r specifier", "register '%.*s' already busy": a length and a text); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_fatal_with_two_values(char *format, int first_value, int second_value) __asm__("FUN_00492590");

char __cdecl report_fatal_with_two_values(char *format, int first_value, int second_value)
{
  lib_sprintf(&diagnostic_message, format, first_value, second_value);
  return report_diagnostic(0x209u);
}
