#include "compiler_abi.h"
int __cdecl insert_action_at_head(int block, unsigned int *action, unsigned short block_flags);

int __cdecl insert_action_at_head(int block, unsigned int *action, unsigned short block_flags)
{
  int old_head;

  old_head = *(unsigned int *)(block + 16);
  *action = old_head;
  action[1] = 0;
  *(unsigned int *)(old_head + 4) = action;
  *(unsigned int *)(block + 16) = action;
  *(unsigned int *)(block + 4) |= block_flags;
  return block_flags;
}
