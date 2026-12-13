#include "compiler_abi.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
char report_diagnostic(unsigned int);
char report_format_0x12(char *Format, int format_argument)
{
  lib_sprintf(&diagnostic_message, Format, format_argument);
  return report_diagnostic(0x12u);
}
