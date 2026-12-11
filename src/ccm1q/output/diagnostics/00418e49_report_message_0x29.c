/* 00418e49 report_message_0x29 (READ: diagnostics: the message to report_diagnostic(0x29)) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char __cdecl report_diagnostic(unsigned int) __asm__("FUN_00490f2c");
char __cdecl report_message_0x29(char *Source) __asm__("FUN_00418e49");

char __cdecl report_message_0x29(char *Source)
{
  lib_strcpy(&diagnostic_message, Source);
  return report_diagnostic(0x29u);
}
