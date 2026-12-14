#include "compiler_abi.h"
#include "flow_blocks.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;

SdsSourceFlowBlock *allocate_flow_block(void)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)bufd_ptrs(block_part_pool, sizeof(*block));
  block->dominator_index = (unsigned int)-1;
  block->weight_or_dominator_rank = 0;
  block->dominator_depth = 1;
  block->innermost_loop = 0;
  block->neighbor_chunks = 0;
  block->branch_context_storage = 0;
  block->reaching_definitions_in = 0;
  block->reaching_definitions_out = 0;
  block->generated_definitions = 0;
  block->killed_definitions = 0;
  block->live_in = 0;
  block->live_out = 0;
  block->live_gen = 0;
  block->live_kill = 0;
  block->next_in_flow_order = 0;
  block->next_in_reverse_flow_order = 0;
  block->deferred_branch_labels = 0;
  block->depth_first_order = (unsigned int)-1;
  return block;
}
