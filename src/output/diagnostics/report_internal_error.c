#include "driver_diagnostics.h"

char *lib_strcpy(char *destination, const char *source);
extern char diagnostic_message;

_Noreturn void report_internal_error(const char *message)
{
  lib_strcpy(&diagnostic_message, message);
  /* This diagnostic always terminates after running the diagnostic hooks. */
  report_diagnostic(SDS_DIAGNOSTIC_INTERNAL | SDS_DIAGNOSTIC_TERMINATE);
  __builtin_unreachable();
}
