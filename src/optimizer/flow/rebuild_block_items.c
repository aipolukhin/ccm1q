#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

void rebuild_block_items(SdsSourceFlowBlock *owner)
{
  SdsAction *action;

  owner->first_statement = 0;
  owner->statement_tail = 0;
  for (action = owner->first_action; action; action = action->next)
  {
    if ( action->kind == SDS_ACTION_ELIDED_EXPRESSION )
    {
      action->kind = SDS_ACTION_NO_OP;
      action->source_statement = 0;
    }
    SdsSourceStatement *item = action->source_statement;
    if ( item )
    {
      item->owner_block = owner;
      item->next = 0;
      item->previous = owner->statement_tail;
      if ( item->previous )
        item->previous->next = item;
      else
        owner->first_statement = item;
      owner->statement_tail = item;
    }
  }
}
