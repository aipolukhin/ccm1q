#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

void clear_folded_exit_action(SdsSourceFlowBlock *block)
{
  SdsAction *action;

  if (!(block->flags & SDS_BLOCK_FOLDED_EXIT))
    return;
  for (action = block->first_action; action; action = action->next) {
    if (action->flags & SDS_ACTION_FOLD) {
      action->flags &= ~SDS_ACTION_FOLD;
      return;
    }
  }
}
