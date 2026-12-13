/* Walk the dominator tree and add a natural loop for each back
 * edge from a predecessor dominated by the current block. */
#include "compiler_abi.h"
#include "dominator_links.h"
extern unsigned int __cdecl add_natural_loop(SdsSourceFlowBlock *, SdsSourceFlowBlock *);
extern int __cdecl block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);
int __cdecl find_back_edges(SdsSourceFlowBlock *first);

int __cdecl find_back_edges(SdsSourceFlowBlock *first)
{
  int result;
  SdsSourceFlowBlock *predecessor;
  int pred_index;
  unsigned short pred_count;
  int child;
  SdsSourceNeighborChunk *pred_chunk;

  for ( pred_chunk = first->neighbor_chunks; pred_chunk; pred_chunk = pred_chunk->next )
  {
    pred_count = pred_chunk->count;
    for ( pred_index = 0; pred_count > pred_index; ++pred_index )
    {
      predecessor = *(&pred_chunk->first_neighbor + pred_index);
      if ( block_in_relation(first, predecessor) )
        add_natural_loop(first, predecessor);
    }
  }
  result = (int)first->first_dominator_child;
  for ( child = result; child; child = result )
  {
    find_back_edges((SdsSourceFlowBlock *)child);
    result = (int)((SdsSourceFlowBlock *)child)->next_dominator_sibling;
  }
  return result;
}
