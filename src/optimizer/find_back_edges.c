/* Discover each edge whose predecessor is dominated by the target. */
#include "compiler_abi.h"
#include "dominator_links.h"
#include "flow_lists.h"

int block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);

void find_back_edges(SdsSourceFlowBlock *first)
{
  for (SdsSourceNeighborChunk *chunk = first->neighbor_chunks; chunk; chunk = chunk->next) {
    unsigned short count = chunk->count;
    for (unsigned short index = 0; index < count; ++index) {
      SdsSourceFlowBlock *predecessor = chunk->neighbors[index];
      if (block_in_relation(first, predecessor))
        add_natural_loop(first, predecessor);
    }
  }
  for (SdsSourceFlowBlock *child = first->first_dominator_child;
       child; child = child->next_dominator_sibling)
    find_back_edges(child);
}
