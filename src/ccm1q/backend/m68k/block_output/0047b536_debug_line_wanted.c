/* 0047b536 debug_line_wanted (READ: opt_32 and (no opt_34 or a symbol class outside 32..80, 101)) */
#include "ccm1q_raw.h"
extern char opt_32 __asm__("DAT_004be672");
extern char opt_34 __asm__("DAT_004be674");
BOOL __cdecl debug_line_wanted(int line_symbol) __asm__("FUN_0047b536");

BOOL __cdecl debug_line_wanted(int line_symbol)
{
  int symbol_class; // [esp+Ch] [ebp-4h]

  if ( line_symbol )
    symbol_class = *(char *)(line_symbol + 20);
  return opt_32 && (!opt_34 || line_symbol && (symbol_class < 32 || symbol_class > 79) && symbol_class != 80 && symbol_class != 101);
}
