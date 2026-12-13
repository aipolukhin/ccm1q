#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char report_diagnostic(unsigned int);
char report_error_with_text(char *format, int reported_text)
{
  lib_sprintf(&diagnostic_message, format, reported_text);
  return report_diagnostic(9u);
}
