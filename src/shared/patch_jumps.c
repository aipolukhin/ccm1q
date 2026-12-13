#include "compiler_abi.h"
extern void __cdecl set_jump_target(int, int);
unsigned int *__cdecl patch_jumps(unsigned int *pending_jumps, int target_block);

unsigned int *__cdecl patch_jumps(unsigned int *pending_jumps, int target_block)
{
  unsigned int *result;
  unsigned int *jump_link;

  result = pending_jumps;
  for ( jump_link = pending_jumps; jump_link; jump_link = (unsigned int *)*jump_link )
  {
    set_jump_target(jump_link[1], target_block);
    result = (unsigned int *)*jump_link;
  }
  return result;
}
