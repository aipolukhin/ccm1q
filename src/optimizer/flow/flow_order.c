/* Construct the depth-first and reverse flow orders. */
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

/* Append the completed block and number the blocks in reverse finish order. */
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

void flow_order_dfs(struct SdsSourceFlowBlock *block)
{
  int case_count;
  int case_index;
  SdsSwitchCaseChunk *case_chunk;

  if ( block && (block->flags & SDS_BLOCK_CHAIN_VISITED) == 0 )
  {
    block->flags |= SDS_BLOCK_CHAIN_VISITED;
    switch ( block->branch_kind )
    {
      case SDS_BRANCH_FALL_THROUGH:
        flow_order_dfs(block->next);
        break;
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_RETURN_MEMORY:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        flow_order_dfs(block->branch_target);
        break;
      case SDS_BRANCH_CONDITIONAL:
        flow_order_dfs(block->branch_target);
        flow_order_dfs(block->next);
        break;
      case SDS_BRANCH_SWITCH:
        flow_order_dfs(block->branch_target);
        for ( case_chunk = block->case_table->targets; case_chunk; case_chunk = case_chunk->next )
        {
          case_count = case_chunk->count;
          for ( case_index = 0; case_count > case_index; ++case_index )
            flow_order_dfs(case_chunk->entries[case_index].target_block);
        }
        break;
      default:
        break;
    }
    append_flow_order_block(block);
  }
}
