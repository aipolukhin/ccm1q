#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
char report_error_with_text(const char *format, int reported_text)
{
  lib_sprintf(&diagnostic_message, format, reported_text);
  return report_diagnostic(9u);
}
