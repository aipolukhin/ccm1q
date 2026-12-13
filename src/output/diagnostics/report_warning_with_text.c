#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl report_warning_with_text(char *format, int text);

char __cdecl report_warning_with_text(char *format, int text)
{
  lib_sprintf(&diagnostic_message, format, text);
  return report_diagnostic(0x1Bu);
}
