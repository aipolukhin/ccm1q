/* 0048f7c0 report_format2_0x1b (READ: diagnostics: sprintf of two arguments to report_diagnostic(0x1b)) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_format2_0x1b(char *Format, int first_argument, int second_argument) __asm__("FUN_0048f7c0");

char __cdecl report_format2_0x1b(char *Format, int first_argument, int second_argument)
{
  lib_sprintf(&diagnostic_message, Format, first_argument, second_argument);
  return report_diagnostic(0x1Bu);
}
