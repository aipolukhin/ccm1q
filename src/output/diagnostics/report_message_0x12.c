#include "compiler_abi.h"
extern char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
extern char report_diagnostic(unsigned int);
char report_message_0x12(char *Source)
{
  lib_strcpy(&diagnostic_message, Source);
  return report_diagnostic(0x12u);
}
