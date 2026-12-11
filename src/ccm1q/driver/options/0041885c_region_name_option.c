/* 0041885c region_name_option (READ: read_options_file option letter L: set_region_name of the text ("region=name"); its message, when it gives one, to the fatal reporter 004916b0; the value set_region_name's. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char *__cdecl set_region_name(int, char *Str) __asm__("FUN_00417d8a");
extern int __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
char *__cdecl region_name_option(int option, char *region_text) __asm__("FUN_0041885c");

char *__cdecl region_name_option(int option, char *region_text)
{
  char *message; // eax

  message = set_region_name(option, region_text);
  if ( message )
    return (char *)report_fatal_error(message);
  return message;
}
