/* 0041471c. Close the current block with a jump, recording a deferred target if needed, then
 * begin a new block. */
#include "ccm1q_raw.h"
extern int __cdecl close_with_labelled_jump(int, int) __asm__("FUN_00408d37");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl ccm1q_record_existing(int) __asm__("FUN_00408c84");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern int *__cdecl alloc_pool_2b30_8(int *) __asm__("FUN_004299f6");
extern int bb_beg() __asm__("FUN_00407a5a");
int __cdecl ccm1q_prepare_record(_DWORD *jump_pair, int label) __asm__("FUN_0041471c");

int __cdecl ccm1q_prepare_record(_DWORD *jump_pair, int label)
{
  _DWORD *new_cell; // [esp+Ch] [ebp-8h] BYREF
  _DWORD *cell; // [esp+10h] [ebp-4h]

  if ( label )
    close_with_labelled_jump(current_block, label);
  else
    ccm1q_record_existing(current_block);
  if ( jump_pair[1] )
  {
    set_jump_target(current_block, jump_pair[1]);
  }
  else
  {
    alloc_pool_2b30_8((int *)&new_cell);
    cell = new_cell;
    *new_cell = *jump_pair;
    cell[1] = current_block;
    *jump_pair = new_cell;
  }
  return bb_beg();
}
