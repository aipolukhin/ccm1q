#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char diagnostic_message;
extern char report_diagnostic(unsigned int);
char report_warning_with_two_texts(char *format, int first_text, int second_text)
{
  lib_sprintf(&diagnostic_message, format, first_text, second_text);
  return report_diagnostic(0x12u);
}
