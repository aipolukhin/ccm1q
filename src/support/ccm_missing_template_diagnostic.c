/* Format an argument and dispatch a fatal internal diagnostic. */
#include "compiler_abi.h"

extern char diagnostic_message[512];
int lib_sprintf(char *, const char *, ...);
char report_diagnostic(unsigned int);
int ccm_missing_template_diagnostic(char *format, int argument)
{
    lib_sprintf(diagnostic_message, format, argument);
    return report_diagnostic(0x229u);
}
