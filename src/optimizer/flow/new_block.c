#include "compiler_abi.h"
#include "ir_action_codes.h"

void reset_listing_action_state(void);
unsigned int allocate_flow_block(int *);
SdsAction *init_block_tail(int);

int new_block(void)
{
  SdsSourceFlowBlock *block;

  reset_listing_action_state();
  allocate_flow_block((int *)&block);
  block->incoming_branches = 0;
  block->emission_label = 0;
  block->branch_kind = SDS_BRANCH_FALL_THROUGH;
  block->flags = 0;
  block->next = 0;
  block->branch_target = 0;
  init_block_tail((int)block);
  block->first_statement = 0;
  block->statement_tail = 0;
  return (int)block;
}
