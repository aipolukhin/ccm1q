#include "compiler_abi.h"
#include "driver_diagnostics.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
char report_internal_message(const char *Source)
{
  lib_strcpy(&diagnostic_message, Source);
  return report_diagnostic(SDS_DIAGNOSTIC_INTERNAL);
}
