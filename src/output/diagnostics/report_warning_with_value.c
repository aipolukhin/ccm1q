#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
char report_warning_with_value(const char *format, int reported_value)
{
  lib_sprintf(&diagnostic_message, format, reported_value);
  return report_diagnostic(0x12u);
}
