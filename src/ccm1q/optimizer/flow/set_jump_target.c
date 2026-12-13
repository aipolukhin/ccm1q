#include "compiler_abi.h"
extern int __cdecl add_predecessors(int, int);
void __cdecl set_jump_target(int jump_block, int target_block);

void __cdecl set_jump_target(int jump_block, int target_block)
{
  if ( jump_block )
  {
    *(unsigned int *)(jump_block + 40) = target_block;
    add_predecessors(target_block, 1);
  }
}
