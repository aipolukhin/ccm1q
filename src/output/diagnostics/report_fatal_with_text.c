#include "driver_diagnostics.h"

int lib_sprintf(char *buffer, const char *format, ...);
extern char diagnostic_message[];

char report_fatal_with_text(char *format, const char *text)
{
    lib_sprintf(diagnostic_message, format, text);
    return report_diagnostic(SDS_DIAGNOSTIC_ERROR | SDS_DIAGNOSTIC_TERMINATE);
}
