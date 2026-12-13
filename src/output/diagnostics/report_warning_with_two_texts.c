#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl report_warning_with_two_texts(char *format, int first_text, int second_text);

char __cdecl report_warning_with_two_texts(char *format, int first_text, int second_text)
{
  lib_sprintf(&diagnostic_message, format, first_text, second_text);
  return report_diagnostic(0x12u);
}
