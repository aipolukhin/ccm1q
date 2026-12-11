/* 00409767 set_jump_target (READ: +0x28 = target, the target's predecessor count (+8) + 1) */
#include "ccm1q_raw.h"
extern int __cdecl add_predecessors(int, int) __asm__("FUN_00407b19");
void __cdecl set_jump_target(int jump_block, int target_block) __asm__("FUN_00409767");

void __cdecl set_jump_target(int jump_block, int target_block)
{
  if ( jump_block )
  {
    *(_DWORD *)(jump_block + 40) = target_block;
    add_predecessors(target_block, 1);
  }
}
