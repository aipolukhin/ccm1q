/* 0048f2d0 BINARY: prepare an internal compiler diagnostic with two text arguments. */
#include "ccm1q_raw.h"

extern int lib_sprintf(char *destination, const char *format, ...) __asm__("_sprintf");
extern char diagnostic_message[] __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int flags) __asm__("FUN_00490f2c");
char __cdecl report_internal_error_with_two_texts(const char *format, const char *first, const char *second) __asm__("FUN_0048f2d0");

char __cdecl report_internal_error_with_two_texts(const char *format, const char *first, const char *second)
{
  lib_sprintf(diagnostic_message, format, first, second);
  return report_diagnostic(0x229u);
}
