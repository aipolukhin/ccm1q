/* Inverse of symbol_debug_flags (0047d17c), from its code: 16 for a symbol with flag 0x2000
   (+9 bit 0x20); 8 for one with a storage class (+0x15) when checked and named other than
   "main" or of kind 116; 8 for flag 0x10 (+8), or kind 16 with flag 1; for kinds 116 and
   118 0x10 / 0x20 by +0x0b bits 2 / 4; for 104 and 98 8 / 0x10 by +9 bits 8 / 0x10; 8 for
   kind 112 under opt_50; 0x20 for kinds 104 and 98 with +0x0b bit 2.  So the symbols, kinds
   and checks a value comes from are those the rules give it for
   (inv_symbol_debug_flags_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char str_main_debug_flags[] __asm__("DAT_004ae664");
extern char opt_50_dialect_debug_flags __asm__("DAT_004be690");
int inv_symbol_debug_flags_holds(const unsigned char *symbol, int kind, int checked, int value)
{
  int f = symbol[9] & 0x20 ? 16 : 0;
  if ( symbol[21] && ((checked && strcmp((const char *)symbol + 48, str_main_debug_flags)) || kind == 116) )
    f |= 8;
  if ( (symbol[8] & 0x10) || (kind == 16 && (symbol[8] & 1)) )
    f |= 8;
  if ( (kind == 116 || kind == 118) && (symbol[11] & 6) )
    f |= symbol[11] & 2 ? 0x10 : 0x20;
  if ( (kind == 104 || kind == 98) && (symbol[9] & 0x18) )
    f |= symbol[9] & 8 ? 8 : 0x10;
  if ( kind == 112 && opt_50_dialect_debug_flags )
    f |= 8;
  if ( (kind == 104 || kind == 98) && (symbol[11] & 2) )
    f |= 0x20;
  return value == f;
}
