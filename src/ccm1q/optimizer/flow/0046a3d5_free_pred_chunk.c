/* 0046a3d5 free_pred_chunk (READ: a predecessor chunk pushed onto the free list 004b8be4) */
#include "ccm1q_raw.h"
extern int pred_chunk_free_list __asm__("DAT_004b8be4");
_DWORD *__cdecl free_pred_chunk(_DWORD *chunk) __asm__("FUN_0046a3d5");

_DWORD *__cdecl free_pred_chunk(_DWORD *chunk)
{
  *chunk = pred_chunk_free_list;
  pred_chunk_free_list = (int)chunk;
  return chunk;
}
