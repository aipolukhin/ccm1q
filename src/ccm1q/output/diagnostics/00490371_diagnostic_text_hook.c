/* 00490371 diagnostic_text_hook (READ: with no text sets the hook flag (DAT_004b5658); with a text and the flag set hands it to 004900dd (the diagnostics' text output)) */
#include "ccm1q_raw.h"
extern char ccm1q_ref_004b5658 __asm__("DAT_004b5658");
extern int __cdecl account_pager_output(const char *text, int extra_lines, int require_stderr_terminal) __asm__("FUN_004900dd");
char __cdecl diagnostic_text_hook(char *text, int flag_value) __asm__("FUN_00490371");

char __cdecl diagnostic_text_hook(char *text, int flag_value)
{
  char result; // al

  if ( text )
  {
    result = ccm1q_ref_004b5658;
    if ( ccm1q_ref_004b5658 )
      result = account_pager_output(text, flag_value, 1);
  }
  if ( !text )
  {
    ccm1q_ref_004b5658 = flag_value;
    return flag_value;
  }
  return result;
}
