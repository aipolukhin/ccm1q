/* 0045635e mark_items_one (READ: each item's state byte not 3 set 1) */
#include "ccm1q_raw.h"
int __cdecl mark_items_one(int block) __asm__("FUN_0045635e");

int __cdecl mark_items_one(int block)
{
  int result; // eax
  int statement; // [esp+Ch] [ebp-4h]

  result = *(_DWORD *)(block + 24);
  for ( statement = result; statement; statement = result )
  {
    if ( *(_BYTE *)(statement + 72) != 3 )
      *(_BYTE *)(statement + 72) = 1;
    result = *(_DWORD *)(statement + 4);
  }
  return result;
}
