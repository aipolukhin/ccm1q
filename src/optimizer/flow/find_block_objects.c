#include "compiler_abi.h"
#include "object_uses.h"
#include "ir_action_codes.h"

void find_block_objects(SdsSourceFlowBlock *block)
{
  for ( SdsAction *action = block->first_action; action; action = action->next )
  {
    if ( action->kind != SDS_ACTION_FUNCTION_ENTRY && action->source_statement )
      find_obj_an(block, action);
  }
}
