#include "compiler_abi.h"
extern int last_action_kind;
extern int diagnostic_position;
int __cdecl insert_action_before_tail(unsigned int *block, int action, unsigned short block_flags);

int __cdecl insert_action_before_tail(unsigned int *block, int action, unsigned short block_flags)
{
  int result;
  unsigned int *previous_action;

  last_action_kind = *(unsigned char *)(action + 21);
  *(unsigned int *)action = 0;
  previous_action = *(unsigned int **)(block[5] + 4);
  *(unsigned int *)(action + 4) = previous_action;
  *(unsigned int *)action = block[5];
  if ( previous_action )
    *previous_action = action;
  else
    block[4] = action;
  *(unsigned int *)(block[5] + 4) = action;
  block[1] |= block_flags;
  result = diagnostic_position;
  **(unsigned int **)(block[5] + 12) = diagnostic_position;
  return result;
}
