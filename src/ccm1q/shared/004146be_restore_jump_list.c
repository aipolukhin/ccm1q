/* 004146be restore_jump_list (READ: puts a saved jump list back) */
#include "ccm1q_raw.h"
int __cdecl restore_jump_list(_DWORD *jump_list, _DWORD *saved_jump_list) __asm__("FUN_004146be");

int __cdecl restore_jump_list(_DWORD *jump_list, _DWORD *saved_jump_list)
{
  int saved_target; // eax

  saved_target = saved_jump_list[1];
  *jump_list = *saved_jump_list;
  jump_list[1] = saved_target;
  return saved_target;
}
