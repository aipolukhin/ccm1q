#include "compiler_abi.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
char report_diagnostic(unsigned int);
char report_format2_0x1b(char *Format, int first_argument, int second_argument)
{
  lib_sprintf(&diagnostic_message, Format, first_argument, second_argument);
  return report_diagnostic(0x1Bu);
}
