#include "driver_diagnostics.h"

extern int lib_sprintf(char *buffer, const char *format, ...);
extern char diagnostic_message[];
extern char __cdecl report_diagnostic(unsigned int flags);

char __cdecl report_fatal_with_text(char *format, const char *text)
{
    lib_sprintf(diagnostic_message, format, text);
    return report_diagnostic(0x209u);
}
