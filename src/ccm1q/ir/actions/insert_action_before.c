#include "compiler_abi.h"
int __cdecl insert_action_before(int block, int before_action, unsigned int *action, unsigned short block_flags);

int __cdecl insert_action_before(int block, int before_action, unsigned int *action, unsigned short block_flags)
{
  *action = before_action;
  action[1] = *(unsigned int *)(before_action + 4);
  *(unsigned int *)(before_action + 4) = action;
  if ( action[1] )
    *(unsigned int *)action[1] = action;
  else
    *(unsigned int *)(block + 16) = action;
  *(unsigned int *)(block + 4) |= block_flags;
  return block_flags;
}
