#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
int __cdecl ccm1q_table_failure(char *Format, int format_argument);

int __cdecl ccm1q_table_failure(char *Format, int format_argument)
{
  lib_sprintf(&diagnostic_message, Format, format_argument);
  return report_diagnostic(0x229u);
}
