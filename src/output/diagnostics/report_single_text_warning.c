#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message[SDS_DIAGNOSTIC_MESSAGE_CAPACITY];
char report_single_text_warning(const char *format, const char *format_argument)
{
  lib_sprintf(diagnostic_message, format, format_argument);
  return report_diagnostic(SDS_DIAGNOSTIC_WARNING);
}
