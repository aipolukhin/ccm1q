#include "compiler_abi.h"

extern int lib_sprintf(char *destination, const char *format, ...);
extern char diagnostic_message[];
extern char report_diagnostic(unsigned int flags);
char report_internal_error_with_two_texts(const char *format, const char *first, const char *second)
{
  lib_sprintf(diagnostic_message, format, first, second);
  return report_diagnostic(0x229u);
}
