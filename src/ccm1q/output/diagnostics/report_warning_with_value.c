#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl report_warning_with_value(char *format, int reported_value);

char __cdecl report_warning_with_value(char *format, int reported_value)
{
  lib_sprintf(&diagnostic_message, format, reported_value);
  return report_diagnostic(0x12u);
}
