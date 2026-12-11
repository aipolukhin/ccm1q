/* 00418ea4 BINARY: dispatch diagnostic 0x1b when the shared output flag is set. */
#include "ccm1q_raw.h"

extern char keep_output_flag __asm__("DAT_004a26ac");
extern char __cdecl report_diagnostic(unsigned int flags) __asm__("FUN_00490f2c");
char __cdecl report_option_warning(void) __asm__("FUN_00418ea4");

char __cdecl report_option_warning(void)
{
  return keep_output_flag ? report_diagnostic(0x1bu) : 0;
}
