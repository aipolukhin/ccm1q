#include "compiler_abi.h"
#include "ir_actions.h"

int insert_action_before(SdsBasicBlock *block, SdsAction *before, SdsAction *action,
                         unsigned short flags)
{
  action->next = before;
  action->previous = before->previous;
  before->previous = action;
  if (action->previous)
    action->previous->next = action;
  else
    block->first_action = action;
  block->flags |= flags;
  return flags;
}
