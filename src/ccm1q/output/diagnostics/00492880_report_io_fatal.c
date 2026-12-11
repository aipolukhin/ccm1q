/* 00492880 report_io_fatal (READ: a fatal I/O error with a plain text (a file name): into diagnostic_message (lib_strcpy), report_diagnostic(0x289) (the system error text after it; the compile stops); the value its. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_io_fatal(char *message_text) __asm__("FUN_00492880");

char __cdecl report_io_fatal(char *message_text)
{
  lib_strcpy(&diagnostic_message, message_text);
  return report_diagnostic(0x289u);
}
