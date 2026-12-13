#include "compiler_abi.h"
unsigned int *__cdecl unlink_action(int block, int *action);

unsigned int *__cdecl unlink_action(int block, int *action)
{
  SdsBasicBlock *owner = (SdsBasicBlock *)block;
  SdsAction *entry = (SdsAction *)action;
  SdsAction *previous_action = entry->previous;
  SdsAction *next_action = entry->next;

  if ( previous_action )
    previous_action->next = next_action;
  else
    owner->first_action = next_action;
  if ( next_action )
    next_action->previous = previous_action;
  else
    *(unsigned int *)(block + 20) = previous_action;
  return (unsigned int *)previous_action;
}
