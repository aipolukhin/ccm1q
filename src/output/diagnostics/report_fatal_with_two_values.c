#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl report_fatal_with_two_values(char *format, int first_value, int second_value);

char __cdecl report_fatal_with_two_values(char *format, int first_value, int second_value)
{
  lib_sprintf(&diagnostic_message, format, first_value, second_value);
  return report_diagnostic(0x209u);
}
