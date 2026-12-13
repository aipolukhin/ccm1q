#include "compiler_abi.h"
extern int add_predecessors(int, int);
void set_jump_target(int jump_block, int target_block)
{
  if ( jump_block )
  {
    *(unsigned int *)(jump_block + 40) = target_block;
    add_predecessors(target_block, 1);
  }
}
