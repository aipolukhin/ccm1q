/* 0048f790 ccm1q_table_failure (READ: diagnostics: sprintf of one argument to report_diagnostic(0x229), the code
   generator's tables' internal failure: no rule, an invalid class; was a trap of the Linux link) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
int __cdecl ccm1q_table_failure(char *Format, int format_argument) __asm__("FUN_0048f790");

int __cdecl ccm1q_table_failure(char *Format, int format_argument)
{
  lib_sprintf(&diagnostic_message, Format, format_argument);
  return report_diagnostic(0x229u);
}
