/* 0047d17c symbol_debug_flags (READ: a symbol's debug record flags (0x10 member function, 8 static / not exported, ...) by its class) */
#include "ccm1q_raw.h"
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004ae664[] __asm__("DAT_004ae664");
extern char opt_50_dialect __asm__("DAT_004be690");
int __cdecl symbol_debug_flags(int symbol, int kind, int check_name) __asm__("FUN_0047d17c");

int __cdecl symbol_debug_flags(int symbol, int kind, int check_name)
{
  int flags; // [esp+10h] [ebp-4h]

  flags = 0;
  if ( (*(_BYTE *)(symbol + 9) & 0x20) != 0 )
    flags = 16;
  if ( *(_BYTE *)(symbol + 21) && (check_name && lib_strcmp((const char *)(symbol + 48), ccm1q_ref_004ae664) || kind == 116) )
    flags |= 8u;
  if ( (*(_BYTE *)(symbol + 8) & 0x10) != 0 || kind == 16 && (*(_BYTE *)(symbol + 8) & 1) != 0 )
    flags |= 8u;
  if ( kind == 116 || kind == 118 )
  {
    if ( (*(_BYTE *)(symbol + 11) & 2) != 0 )
    {
      flags |= 0x10u;
    }
    else if ( (*(_BYTE *)(symbol + 11) & 4) != 0 )
    {
      flags |= 0x20u;
    }
  }
  if ( kind == 104 || kind == 98 )
  {
    if ( (*(_BYTE *)(symbol + 9) & 8) != 0 )
    {
      flags |= 8u;
    }
    else if ( (*(_BYTE *)(symbol + 9) & 0x10) != 0 )
    {
      flags |= 0x10u;
    }
  }
  if ( kind == 112 && opt_50_dialect )
    flags |= 8u;
  if ( kind == 104 && (*(_BYTE *)(symbol + 11) & 2) != 0 )
    flags |= 0x20u;
  if ( kind == 98 && (*(_BYTE *)(symbol + 11) & 2) != 0 )
    return flags | 0x20;
  return flags;
}
