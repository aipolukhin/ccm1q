/* 00490630 report_fatal_with_text (READ: a fatal error format with one text: printed into diagnostic_message (sprintf), report_diagnostic(0x209) (sds_main's "usage: %s optfile source.c ..." with the program name, open_assembly_output's and finish_output's "file name conflict '%s'" with the input's base name); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_fatal_with_text(char *format, int reported_text) __asm__("FUN_00490630");

char __cdecl report_fatal_with_text(char *format, int reported_text)
{
  lib_sprintf(&diagnostic_message, format, reported_text);
  return report_diagnostic(0x209u);
}
