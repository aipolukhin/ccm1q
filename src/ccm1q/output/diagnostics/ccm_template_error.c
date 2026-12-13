/* Add the template text to the diagnostic context and issue diagnostic 0x229. */
#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl ccm_template_error(char *message);

char __cdecl ccm_template_error(char *message)
{
  lib_strcpy(&diagnostic_message, message);
  return report_diagnostic(0x229u);
}
