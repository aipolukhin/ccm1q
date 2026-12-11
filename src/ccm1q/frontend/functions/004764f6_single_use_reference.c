/* 004764f6 single_use_reference (READ: an item (not a kind-7 block start without +4) with exactly one use counted once: a class use (+0x0c) with +0x26 1 or a plain one with +0x21 1, no other counted) */
#include "ccm1q_raw.h"
BOOL __cdecl single_use_reference(_DWORD *item) __asm__("FUN_004764f6");

BOOL __cdecl single_use_reference(_DWORD *item)
{
  int *reference; // [esp+10h] [ebp-Ch]
  int *only_use; // [esp+18h] [ebp-4h]

  if ( !item[1] && *(_BYTE *)(item[3] + 36) == 7 )
    return 0;
  only_use = nullptr;
  for ( reference = (int *)item[7]; reference; reference = (int *)*reference )
  {
    if ( reference[3] && *((_BYTE *)reference + 38) )
    {
      if ( *((char *)reference + 38) > 1 || only_use )
        return 0;
      only_use = reference;
    }
    if ( !reference[3] && *((_BYTE *)reference + 33) )
    {
      if ( *((unsigned __int8 *)reference + 33) > 1u || only_use )
        return 0;
      only_use = reference;
    }
  }
  return only_use != nullptr;
}
