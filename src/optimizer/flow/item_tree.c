#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

SdsExpression *item_tree(const SdsSourceStatement *statement)
{
  const SdsAction *action = statement->action_or_context;

  switch ( action->kind )
  {
    case SDS_ACTION_EXPRESSION:
    case SDS_ACTION_BIND_TEMPORARY:
    case SDS_ACTION_ASSIGN_PARAMETER:
      return action->expression;
    case SDS_ACTION_BLOCK_TAIL:
      break;
    default:
      return 0;
  }

  const SdsSourceFlowBlock *block = statement->owner_block;
  switch ( block->branch_kind )
  {
    case SDS_BRANCH_CONDITIONAL:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_SWITCH:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      return block->branch_expression;
    default:
      return 0;
  }
}
