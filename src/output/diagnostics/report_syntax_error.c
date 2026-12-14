#include "compiler_abi.h"
#include "driver_diagnostics.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
char report_syntax_error(const char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(0x1009u);
}
