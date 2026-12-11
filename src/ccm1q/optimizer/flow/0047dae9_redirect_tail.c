/* 0047dae9 redirect_tail (READ: opt_tail: a1's code from a2 removed (remove_code), its labels from a2 moved to a3's head (move_labels), a1 a jump to a3) */
#include "ccm1q_raw.h"
extern void __cdecl sub_pred(int, int) __asm__("FUN_0046a54f");
extern int __cdecl add_predecessors(int, int) __asm__("FUN_00407b19");
extern int __cdecl remove_code(int, int) __asm__("FUN_0040a83e");
extern void __cdecl move_labels(int, int, int, int) __asm__("FUN_0040a65b");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern void __cdecl add_predecessor(int, int) __asm__("FUN_0046a3f2");
extern int __cdecl bbc_hascode(int) __asm__("FUN_0040a4e6");
int __cdecl redirect_tail(int block, int merge_action, int branch_block) __asm__("FUN_0047dae9");

int __cdecl redirect_tail(int block, int merge_action, int branch_block)
{
  int result; // eax
  int old_target; // [esp+Ch] [ebp-4h]

  if ( *(_BYTE *)(block + 36) == 1 )
  {
    sub_pred(*(_DWORD *)block, block);
  }
  else
  {
    old_target = *(_DWORD *)(block + 40);
    add_predecessors(old_target, -1);
    sub_pred(old_target, block);
  }
  remove_code(block, merge_action);
  move_labels(branch_block, block, merge_action, 0);
  *(_BYTE *)(block + 36) = 2;
  set_jump_target(block, branch_block);
  add_predecessor(branch_block, block);
  bbc_hascode(block);
  result = *(_DWORD *)block;
  *(_DWORD *)(*(_DWORD *)block + 4) |= 0x20000u;
  return result;
}
