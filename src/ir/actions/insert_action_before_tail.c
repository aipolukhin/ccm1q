#include "compiler_abi.h"
#include "ir_actions.h"

extern int last_action_kind;
extern int diagnostic_position;

int insert_action_before_tail(SdsBasicBlock *block, SdsAction *action, unsigned short flags)
{
  last_action_kind = action->kind;
  insert_action_before(block, block->last_action, action, flags);
  block->last_action->source_statement->diagnostic_position = diagnostic_position;
  return diagnostic_position;
}
