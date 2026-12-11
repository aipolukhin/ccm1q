/* 00447959 set_statement_position (READ: diagnostic position from a statement symbol (class 32..79: its line), noted under opt_32 without opt_34) */
#include "ccm1q_raw.h"
extern int __cdecl set_diagnostic_position(int a1) __asm__("FUN_0041baa3");
extern int last_statement_symbol __asm__("DAT_004bd608");
extern char opt_34 __asm__("DAT_004be674");
extern char opt_32 __asm__("DAT_004be672");
int __cdecl set_statement_position(int symbol) __asm__("FUN_00447959");

int __cdecl set_statement_position(int symbol)
{
  if ( *(char *)(symbol + 20) < 32 || *(char *)(symbol + 20) > 79 )
    return set_diagnostic_position(0);
  if ( opt_32 )
  {
    if ( !opt_34 )
      last_statement_symbol = symbol;
  }
  return set_diagnostic_position(*(unsigned __int16 *)(symbol + 18));
}
