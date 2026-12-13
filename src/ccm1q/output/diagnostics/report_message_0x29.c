#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char diagnostic_message;
extern char __cdecl report_diagnostic(unsigned int);
char __cdecl report_message_0x29(char *Source);

char __cdecl report_message_0x29(char *Source)
{
  lib_strcpy(&diagnostic_message, Source);
  return report_diagnostic(0x29u);
}
