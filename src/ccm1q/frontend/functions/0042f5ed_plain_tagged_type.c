/* 0042f5ed plain_tagged_type (READ: a type header without derivations whose kind is 9, 10 or 12 (enum, struct, union)) */
#include "ccm1q_raw.h"
BOOL __cdecl plain_tagged_type(_BYTE *type_bytes) __asm__("FUN_0042f5ed");

BOOL __cdecl plain_tagged_type(_BYTE *type_bytes)
{
  BOOL result; // eax
  int base_kind; // [esp+Ch] [ebp-4h]

  result = false;
  if ( !type_bytes[1] )
  {
    base_kind = *type_bytes & 0xF;
    if ( base_kind == 10 || base_kind == 12 || base_kind == 9 )
      return true;
  }
  return result;
}
