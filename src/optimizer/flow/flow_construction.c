/* Open, close and connect blocks while building the flow graph. */
#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "driver_diagnostics.h"
#include "ir_actions.h"
#include "options_file.h"

void reset_listing_action_state(void);
extern char str_bb_beg[];
SdsAction **alloc_action(SdsAction **output);

SdsSourceFlowBlock *new_block(void)
{
  SdsSourceFlowBlock *block;

  reset_listing_action_state();
  block = allocate_flow_block();
  block->incoming_branches = 0;
  block->emission_label = 0;
  block->branch_kind = SDS_BRANCH_FALL_THROUGH;
  block->flags = 0;
  block->next = 0;
  block->branch_target = 0;
  init_block_tail(block);
  block->first_statement = 0;
  block->statement_tail = 0;
  return block;
}

SdsSourceFlowBlock *begin_flow_block(void)
{
  if ( current_block->flags & SDS_BLOCK_ENDED )
  {
    SdsSourceFlowBlock *successor = new_block();
    switch ( current_block->branch_kind )
    {
      case SDS_BRANCH_NONE:
        report_internal_error(str_bb_beg);
        break;
      case SDS_BRANCH_FALL_THROUGH:
      case SDS_BRANCH_CONDITIONAL:
        successor->flags = SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
        break;
      default:
        break;
    }
    successor->next = current_block->next;
    current_block->next = successor;
    current_block = successor;
  }
  return current_block;
}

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

void set_jump_target(SdsSourceFlowBlock *jump_block, SdsSourceFlowBlock *target_block)
{
  if ( jump_block )
  {
    jump_block->branch_target = target_block;
    adjust_incoming_branch_count(target_block, 1);
  }
}
