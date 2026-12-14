#include "compiler_abi.h"
#include "driver_diagnostics.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
char report_fatal_error(char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(SDS_DIAGNOSTIC_ERROR | SDS_DIAGNOSTIC_TERMINATE);
}
