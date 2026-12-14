#include "driver_diagnostics.h"

char *lib_strcpy(char *destination, const char *source);
char report_diagnostic(unsigned int flags);
extern char diagnostic_message;

_Noreturn void report_internal_error(const char *message)
{
  lib_strcpy(&diagnostic_message, message);
  /* This diagnostic always terminates after running the diagnostic hooks. */
  report_diagnostic(0x229u);
  __builtin_unreachable();
}
