/* Format one 32-bit argument into the internal diagnostic buffer
 * and dispatch it with the original internal, fatal flags. */
#include "compiler_abi.h"
extern char diagnostic_message[512];
extern int lib_sprintf(char *, const char *, ...);
extern char report_diagnostic(unsigned int);
int ccm_missing_template_diagnostic(char *format, int argument);

int ccm_missing_template_diagnostic(char *format, int argument)
{
    lib_sprintf(diagnostic_message, format, argument);
    return report_diagnostic(0x229u);
}
