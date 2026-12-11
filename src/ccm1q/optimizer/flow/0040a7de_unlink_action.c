/* 0040a7de unlink_action (READ: an action unlinked from its block's list (+0x10 head, +0x14 tail)) */
#include "ccm1q_raw.h"
_DWORD *__cdecl unlink_action(int block, int *action) __asm__("FUN_0040a7de");

_DWORD *__cdecl unlink_action(int block, int *action)
{
  SdsCompilerBlockCandidate *owner = (SdsCompilerBlockCandidate *)block;
  SdsCompilerActionCandidate *entry = (SdsCompilerActionCandidate *)action;
  SdsCompilerActionCandidate *previous_action = entry->previous;
  SdsCompilerActionCandidate *next_action = entry->next;

  if ( previous_action )
    previous_action->next = next_action;
  else
    owner->action_list_10 = next_action;
  if ( next_action )
    next_action->previous = previous_action;
  else
    *(_DWORD *)(block + 20) = previous_action;
  return (_DWORD *)previous_action;
}
