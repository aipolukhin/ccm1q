#include "ir_actions.h"
#include "flow_lists.h"

extern int diagnostic_position;

SdsSourceStatement *new_item(SdsSourceFlowBlock *block, SdsAction *action)
{
  SdsSourceStatement *statement = allocate_item();

  statement->owner_block = block;
  statement->action_or_context = action;
  statement->diagnostic_position = diagnostic_position;
  return statement;
}
