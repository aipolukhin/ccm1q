/* 00442fba number_blocks (READ: each block's index at +0x38, flags 0x40200 cleared, then mark_reachable from the first block and from every block flagged 0x20 (marked 0x40000)) */
#include "ccm1q_raw.h"
extern void __cdecl mark_reachable(_DWORD *) __asm__("FUN_00443058");
_DWORD *__cdecl number_blocks(_DWORD *first_block) __asm__("FUN_00442fba");

_DWORD *__cdecl number_blocks(_DWORD *first_block)
{
  _DWORD *result; // eax
  _DWORD *block; // [esp+Ch] [ebp-8h]
  _DWORD *labelled_block; // [esp+Ch] [ebp-8h]
  int ordinal; // [esp+10h] [ebp-4h]

  ordinal = 0;
  for ( block = first_block; block; block = (_DWORD *)*block )
  {
    block[14] = ordinal++;
    block[1] &= 0xFFFBFDFF;
  }
  mark_reachable(first_block);
  result = first_block;
  for ( labelled_block = first_block; labelled_block; labelled_block = (_DWORD *)*labelled_block )
  {
    if ( (labelled_block[1] & 0x20) != 0 )
    {
      labelled_block[1] |= 0x40000u;
      mark_reachable(labelled_block);
    }
    result = (_DWORD *)*labelled_block;
  }
  return result;
}
