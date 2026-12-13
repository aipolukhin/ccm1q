#include "compiler_abi.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
char report_diagnostic(unsigned int);
char report_warning_with_text(char *format, int text)
{
  lib_sprintf(&diagnostic_message, format, text);
  return report_diagnostic(0x1Bu);
}
