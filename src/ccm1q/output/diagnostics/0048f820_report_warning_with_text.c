/* 0048f820 report_warning_with_text (READ: diagnostics: the format with one word printed into diagnostic_message (sprintf), report_diagnostic(0x1b): a class warning (an info under lint): truncation, implicit int return, unused value, unreachable code, conversion, used before set. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_warning_with_text(char *format, int text) __asm__("FUN_0048f820");

char __cdecl report_warning_with_text(char *format, int text)
{
  lib_sprintf(&diagnostic_message, format, text);
  return report_diagnostic(0x1Bu);
}
