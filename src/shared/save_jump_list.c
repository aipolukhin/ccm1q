#include "compiler_abi.h"
unsigned int *__cdecl save_jump_list(unsigned int *current_jumps, unsigned int *saved_jumps);

unsigned int *__cdecl save_jump_list(unsigned int *current_jumps, unsigned int *saved_jumps)
{
  int saved_target;

  saved_target = current_jumps[1];
  *saved_jumps = *current_jumps;
  saved_jumps[1] = saved_target;
  *current_jumps = 0;
  current_jumps[1] = 0;
  return current_jumps;
}
