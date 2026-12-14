#include "compiler_abi.h"
#include "flow_blocks.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"

extern char str_find_dfst[];

void build_depth_first_order(SdsSourceFlowBlock *first)
{
  SdsSourceFlowBlock *block;

  ccm1q_flow_ordinal = 0;
  for (block = first; block; block = block->next) {
    block->flags &= ~SDS_BLOCK_CHAIN_VISITED;
    ++ccm1q_flow_ordinal;
  }

  ccm1q_flow_tail = 0;
  ccm1q_flow_head = 0;
  flow_order_dfs(first);
  for (block = first; block; block = block->next) {
    if (!(block->flags & SDS_BLOCK_CHAIN_VISITED))
      append_flow_order_block(block);
    block->flags &= ~SDS_BLOCK_CHAIN_VISITED;
  }
  if (ccm1q_flow_ordinal)
    report_internal_error(str_find_dfst);
}
