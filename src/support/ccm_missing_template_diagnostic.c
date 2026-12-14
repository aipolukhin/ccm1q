/* Format an argument and dispatch a fatal internal diagnostic. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char diagnostic_message[SDS_DIAGNOSTIC_MESSAGE_CAPACITY];
int lib_sprintf(char *, const char *, ...);
int ccm_missing_template_diagnostic(char *format, int argument)
{
    lib_sprintf(diagnostic_message, format, argument);
    return report_diagnostic(0x229u);
}
