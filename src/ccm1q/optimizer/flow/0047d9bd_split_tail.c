/* 0047d9bd split_tail (READ: opt_tail's new branch point: a new block after a1 holding a1's actions from a2 on (a1's exit, target, tree), a1 a fall-through into it) */
#include "ccm1q_raw.h"
extern int new_block() __asm__("FUN_004079d5");
extern void __cdecl replace_in_successor_preds(int *, int *) __asm__("FUN_0046a629");
extern void __cdecl add_predecessor(int, int) __asm__("FUN_0046a3f2");
extern int __cdecl bbc_hascode(int) __asm__("FUN_0040a4e6");
int __cdecl split_tail(int block, int merge_action) __asm__("FUN_0047d9bd");

int __cdecl split_tail(int block, int merge_action)
{
  _DWORD *before_merge; // [esp+10h] [ebp-14h]
  int branch_block; // [esp+14h] [ebp-10h]
  int block_end; // [esp+18h] [ebp-Ch]
  int branch_end; // [esp+20h] [ebp-4h]

  branch_block = new_block();
  *(_DWORD *)(branch_block + 56) = 0;
  *(_BYTE *)(branch_block + 36) = *(_BYTE *)(block + 36);
  *(_DWORD *)(branch_block + 4) |= 0x20Au;
  *(_BYTE *)(block + 36) = 1;
  *(_DWORD *)(branch_block + 40) = *(_DWORD *)(block + 40);
  *(_DWORD *)(branch_block + 44) = *(_DWORD *)(block + 44);
  *(_DWORD *)(branch_block + 48) = *(_DWORD *)(block + 48);
  *(_DWORD *)(branch_block + 52) = *(_DWORD *)(block + 52);
  branch_end = *(_DWORD *)(branch_block + 20);
  block_end = *(_DWORD *)(block + 20);
  before_merge = *(_DWORD **)(merge_action + 4);
  if ( before_merge )
    *before_merge = branch_end;
  else
    *(_DWORD *)(block + 16) = branch_end;
  *(_DWORD *)(branch_end + 4) = before_merge;
  *(_DWORD *)(block + 20) = branch_end;
  *(_DWORD *)(merge_action + 4) = 0;
  *(_DWORD *)(branch_block + 16) = merge_action;
  *(_DWORD *)(branch_block + 20) = block_end;
  *(_DWORD *)branch_block = *(_DWORD *)block;
  *(_DWORD *)block = branch_block;
  replace_in_successor_preds((int *)block, (int *)branch_block);
  add_predecessor(branch_block, block);
  bbc_hascode(branch_block);
  bbc_hascode(block);
  return branch_block;
}
