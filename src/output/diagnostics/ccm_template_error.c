/* Add the template text to the diagnostic context and issue diagnostic 0x229. */
#include "compiler_abi.h"
extern char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
extern char report_diagnostic(unsigned int);
char ccm_template_error(char *message)
{
  lib_strcpy(&diagnostic_message, message);
  return report_diagnostic(0x229u);
}
