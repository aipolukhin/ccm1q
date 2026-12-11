/* 00418e6f report_virtual_memory_failure (READ: IDA 00418e75–00418e97: a leading dash selects the original out-of-memory text. Otherwise forwards the prepared diagnostic with code 0x229.) */
#include "ccm1q_raw.h"
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char str_out_of_memory_compile_again_wit[] __asm__("s_Out_of_memory._Compile_again_wit_004a2920");
extern char __cdecl report_fatal_error(char *) __asm__("FUN_004916b0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_virtual_memory_failure(void) __asm__("FUN_00418e6f");

char __cdecl report_virtual_memory_failure(void)
{
  if (diagnostic_message == '-')
    report_fatal_error(str_out_of_memory_compile_again_wit);
  return report_diagnostic(0x229u);
}
