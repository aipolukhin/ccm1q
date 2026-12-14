#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

void reset_listing_action_state(void);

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
