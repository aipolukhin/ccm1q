/* 0040b07e rebuild_items (READ: rebuild_block_items on every block) */
#include "ccm1q_raw.h"
extern int *__cdecl rebuild_block_items(_DWORD *) __asm__("FUN_0040af9b");
_DWORD *__cdecl rebuild_items(_DWORD *first_block) __asm__("FUN_0040b07e");

_DWORD *__cdecl rebuild_items(_DWORD *first_block)
{
  _DWORD *result; // eax
  _DWORD *block; // [esp+Ch] [ebp-4h]

  result = first_block;
  for ( block = first_block; block; block = (_DWORD *)*block )
  {
    rebuild_block_items(block);
    result = (_DWORD *)*block;
  }
  return result;
}
