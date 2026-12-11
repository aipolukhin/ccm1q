/* 004916b0 report_fatal_error (READ: a fatal error with a plain text: the text into diagnostic_message (lib_strcpy), report_diagnostic(0x209) (class 0x200: the compile stops) ("bad options file", "too many -a options", I/O and name length failures); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_fatal_error(char *message_text) __asm__("FUN_004916b0");

char __cdecl report_fatal_error(char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(0x209u);
}
