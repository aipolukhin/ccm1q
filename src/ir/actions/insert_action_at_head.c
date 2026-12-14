#include "compiler_abi.h"
#include "ir_actions.h"

int insert_action_at_head(SdsBasicBlock *block, SdsAction *action, unsigned short flags)
{
  action->next = block->first_action;
  action->previous = 0;
  action->next->previous = action;
  block->first_action = action;
  block->flags |= flags;
  return flags;
}
