/* 0046a4f1 new_pred_chunk (READ: a predecessor chunk from the free list or a new block) */
#include "ccm1q_raw.h"
extern int pred_chunk_free_list __asm__("DAT_004b8be4");
extern _DWORD *__cdecl allocate_block28_3c(_DWORD *a1) __asm__("FUN_00429de0");
int new_pred_chunk() __asm__("FUN_0046a4f1");

int new_pred_chunk()
{
  int chunk_address; // [esp+Ch] [ebp-8h] BYREF
  _DWORD *chunk; // [esp+10h] [ebp-4h]

  if ( pred_chunk_free_list )
  {
    chunk_address = pred_chunk_free_list;
    pred_chunk_free_list = *(_DWORD *)pred_chunk_free_list;
  }
  else
  {
    allocate_block28_3c(&chunk_address);
  }
  chunk = (_DWORD *)chunk_address;
  *(_WORD *)(chunk_address + 4) = 0;
  *chunk = 0;
  return chunk_address;
}
