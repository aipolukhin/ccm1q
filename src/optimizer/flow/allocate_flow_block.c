#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
unsigned int *clear_quad_block(unsigned int *words);
unsigned int *clear_quad(unsigned int *words);

unsigned int *allocate_flow_block(unsigned int *output_slot)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)bufd_ptrs(block_part_pool, sizeof(*block));
  *output_slot = (unsigned int)block;
  block->dominator_index = (unsigned int)-1;
  block->weight_or_dominator_rank = 0;
  block->dominator_depth = 1;
  block->innermost_loop = 0;
  block->neighbor_chunks = 0;
  block->branch_context_storage = 0;
  clear_quad_block((unsigned int *)&block->reaching_definitions_in);
  clear_quad((unsigned int *)&block->live_in);
  block->next_in_flow_order = 0;
  block->next_in_reverse_flow_order = 0;
  block->deferred_branch_labels = 0;
  block->depth_first_order = (unsigned int)-1;
  return output_slot;
}
