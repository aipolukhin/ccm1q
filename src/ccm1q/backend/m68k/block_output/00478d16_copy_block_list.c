/* 00478d16 copy_block_list (READ: a list of 128-byte blocks, one per source block, copied or with word 1 cleared) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl allocate_block128(_DWORD *a1) __asm__("FUN_004298f3");
const void **__cdecl copy_block_list(_DWORD *list, int source, int copy_flag) __asm__("FUN_00478d16");

const void **__cdecl copy_block_list(_DWORD *list, int source, int copy_flag)
{
  const void **result; // eax
  _DWORD *block; // [esp+Ch] [ebp-Ch] BYREF
  _DWORD *copy; // [esp+10h] [ebp-8h]
  const void **source_block; // [esp+14h] [ebp-4h]

  *list = 0;
  list[1] = 0;
  result = *(const void ***)(source + 4);
  for ( source_block = result; source_block; source_block = (const void **)*source_block )
  {
    allocate_block128(&block);
    copy = block;
    if ( copy_flag )
      qmemcpy(copy, source_block, 0x80u);
    else
      copy[1] = 0;
    *copy = 0;
    if ( list[1] )
      *(_DWORD *)list[1] = block;
    else
      *list = block;
    list[1] = block;
    result = (const void **)*source_block;
  }
  return result;
}
