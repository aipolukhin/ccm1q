#include "compiler_abi.h"
int __cdecl restore_jump_list(unsigned int *jump_list, unsigned int *saved_jump_list);

int __cdecl restore_jump_list(unsigned int *jump_list, unsigned int *saved_jump_list)
{
  int saved_target;

  saved_target = saved_jump_list[1];
  *jump_list = *saved_jump_list;
  jump_list[1] = saved_target;
  return saved_target;
}
