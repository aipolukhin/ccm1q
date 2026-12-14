/* Append the completed block and number the blocks in reverse finish order. */
#include "compiler_abi.h"
#include "flow_blocks.h"

void append_flow_order_block(SdsSourceFlowBlock *block)
{
  block->next_in_reverse_flow_order = 0;
  block->next_in_flow_order = ccm1q_flow_tail;
  block->depth_first_order = ccm1q_flow_ordinal--;
  if (ccm1q_flow_tail)
    ccm1q_flow_tail->next_in_reverse_flow_order = block;
  else
    ccm1q_flow_head = block;
  ccm1q_flow_tail = block;
}
