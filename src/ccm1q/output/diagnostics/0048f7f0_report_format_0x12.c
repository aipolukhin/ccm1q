/* 0048f7f0 report_format_0x12 (READ: diagnostics: sprintf of one argument to report_diagnostic(0x12)) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_format_0x12(char *Format, int format_argument) __asm__("FUN_0048f7f0");

char __cdecl report_format_0x12(char *Format, int format_argument)
{
  lib_sprintf(&diagnostic_message, Format, format_argument);
  return report_diagnostic(0x12u);
}
