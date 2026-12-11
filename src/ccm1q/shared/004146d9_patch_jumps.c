/* 004146d9 patch_jumps (READ: set_jump_target of every pending jump of a list ({entries, target}) to the block) */
#include "ccm1q_raw.h"
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
_DWORD *__cdecl patch_jumps(_DWORD *pending_jumps, int target_block) __asm__("FUN_004146d9");

_DWORD *__cdecl patch_jumps(_DWORD *pending_jumps, int target_block)
{
  _DWORD *result; // eax
  _DWORD *jump_link; // [esp+Ch] [ebp-4h]

  result = pending_jumps;
  for ( jump_link = pending_jumps; jump_link; jump_link = (_DWORD *)*jump_link )
  {
    set_jump_target(jump_link[1], target_block);
    result = (_DWORD *)*jump_link;
  }
  return result;
}
