/* Add the pragma text to the diagnostic context and emit warning 27. */
#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
extern unsigned int __cdecl report_diagnostic(int);
int __cdecl ccm_pragma_warning(char *message);

int __cdecl ccm_pragma_warning(char *message)
{
  lib_strcpy(&diagnostic_message, message);
  return report_diagnostic(27);
}
