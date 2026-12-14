#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "options_file.h"
#include "ir_action_codes.h"


SdsAction **alloc_action(SdsAction **output);
void init_block_tail(SdsSourceFlowBlock *block)
{
  SdsActionContext saved_context;
  SdsAction *output;

  if ( compiler_options.refresh_block_tail_context )
  {
    save_action_context((SdsBasicBlock *)block, &saved_context);
    restore_action_context((SdsBasicBlock *)block, &saved_context);
  }
  alloc_action(&output);
  output->next = 0;
  output->previous = 0;
  output->kind = SDS_ACTION_BLOCK_TAIL;
  output->source_statement = new_item(block, output);
  block->first_action = output;
  block->last_action = output;
}
