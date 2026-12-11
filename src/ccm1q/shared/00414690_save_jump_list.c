/* 00414690 save_jump_list (READ: moves a jump list ({entries, target}) into a save slot and clears it (a loop or switch opens its own break/continue list)) */
#include "ccm1q_raw.h"
_DWORD *__cdecl save_jump_list(_DWORD *current_jumps, _DWORD *saved_jumps) __asm__("FUN_00414690");

_DWORD *__cdecl save_jump_list(_DWORD *current_jumps, _DWORD *saved_jumps)
{
  int saved_target; // eax

  saved_target = current_jumps[1];
  *saved_jumps = *current_jumps;
  saved_jumps[1] = saved_target;
  *current_jumps = 0;
  current_jumps[1] = 0;
  return current_jumps;
}
