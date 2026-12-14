#include "compiler_abi.h"
#include "driver_diagnostics.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
char report_message_0x29(const char *Source)
{
  lib_strcpy(&diagnostic_message, Source);
  return report_diagnostic(0x29u);
}
