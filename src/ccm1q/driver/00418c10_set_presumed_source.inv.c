/* Inverse of set_presumed_source (00418c10), from its code: a name of 1026 characters or
   more is the fatal "source filename too long" (004916b0); else presumed_file_name the
   name, source_file_name and diagnostic_position cleared, the position hook
   format_current_position.  So those before are lost (any): the name is presumed_file_name
   now (inv_set_presumed_source_holds: 1 when the state after is the call's for the name, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char presumed_file_name_presumed[1032] __asm__("DAT_004a2e30");
extern char source_file_name_presumed __asm__("DAT_004a3238");
extern int diagnostic_position_presumed __asm__("DAT_004bdcac");
extern void *position_hook_presumed __asm__("DAT_004b58e0");
extern int __cdecl format_current_position_presumed(void) __asm__("FUN_00418c6b");
int inv_set_presumed_source_holds(const char *name)
{
  return strlen(name) < 0x402 && !strcmp(presumed_file_name_presumed, name) && !source_file_name_presumed && !diagnostic_position_presumed
         && position_hook_presumed == (void *)format_current_position_presumed;
}
