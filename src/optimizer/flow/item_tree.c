#include "compiler_abi.h"
#include "ir_action_codes.h"

int item_tree(int statement_address)
{
  const SdsSourceStatement *statement = (const SdsSourceStatement *)statement_address;
  const SdsAction *action = statement->action_or_context;

  switch ( action->kind )
  {
    case SDS_ACTION_EXPRESSION:
    case SDS_ACTION_BIND_TEMPORARY:
    case SDS_ACTION_ASSIGN_PARAMETER:
      return (int)action->expression;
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
      return (int)block->branch_expression;
    default:
      return 0;
  }
}
