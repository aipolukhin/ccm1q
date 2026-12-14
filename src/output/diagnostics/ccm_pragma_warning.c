/* Add the pragma text to the diagnostic context and emit warning 27. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
int ccm_pragma_warning(const char *message)
{
  lib_strcpy(&diagnostic_message, message);
  return report_diagnostic(27);
}
