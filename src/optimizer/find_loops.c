#include "compiler_abi.h"
#include "flow_lists.h"

void find_back_edges(SdsSourceFlowBlock *first);

void find_loops(SdsSourceFlowBlock *first)
{
  loop_roots = 0;
  for (SdsSourceFlowBlock *root = first; root; root = root->next_dominator_sibling)
    find_back_edges(root);

  for (SdsSourceFlowBlock *block = first; block; block = block->next) {
    if (block->innermost_loop)
      block->weight_or_dominator_rank = block->innermost_loop->depth;
  }
}
