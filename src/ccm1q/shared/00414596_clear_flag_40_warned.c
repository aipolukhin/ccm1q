/* 00414596 clear_flag_40_warned (READ: the flags without 0x40; with it set and the warning on (opt_19), a warning (DAT_004a2118)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern char unreachable_statement_warning[] __asm__("DAT_004a2118");
extern _DWORD warning_enabled(_DWORD, const char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
unsigned int __cdecl clear_flag_40_warned(int flags_word) __asm__("FUN_00414596");

unsigned int __cdecl clear_flag_40_warned(int flags_word)
{
  if ( warning_enabled(opt_19, unreachable_statement_warning) && (flags_word & 0x40) != 0 )
    ccm_pragma_warning(unreachable_statement_warning);
  return flags_word & 0xFFFFFFBF;
}
