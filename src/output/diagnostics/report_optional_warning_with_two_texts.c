#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message[SDS_DIAGNOSTIC_MESSAGE_CAPACITY];
char report_optional_warning_with_two_texts(const char *format, const char *first_argument, const char *second_argument)
{
  lib_sprintf(diagnostic_message, format, first_argument, second_argument);
  return report_diagnostic(SDS_DIAGNOSTIC_OPTIONAL_WARNING);
}
