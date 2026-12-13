#include "compiler_abi.h"
extern char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
extern char report_diagnostic(unsigned int);
char report_syntax_error(char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(0x1009u);
}
