#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_sprintf(char *destination, const char *format, ...);
extern char diagnostic_message[];
char report_internal_error_with_two_texts(const char *format, const char *first, const char *second)
{
  lib_sprintf(diagnostic_message, format, first, second);
  return report_diagnostic(SDS_DIAGNOSTIC_INTERNAL | SDS_DIAGNOSTIC_TERMINATE);
}
