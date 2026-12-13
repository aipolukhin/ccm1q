#include "compiler_abi.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
char report_diagnostic(unsigned int);
char ccm_raw_template_message(char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(9u);
}
