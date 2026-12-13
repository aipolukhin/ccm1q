#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char report_diagnostic(unsigned int);
char ccm_template_diagnostic(char *message_format, int message_argument)
{
  lib_sprintf(&diagnostic_message, message_format, message_argument);
  return report_diagnostic(0x229u);
}
