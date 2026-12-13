#include "compiler_abi.h"

SdsSourceNeighborChunk *new_pred_chunk(void);

void add_predecessor(int successor_address, int predecessor_address)
{
  SdsSourceFlowBlock *successor = (SdsSourceFlowBlock *)successor_address;
  SdsSourceFlowBlock *predecessor = (SdsSourceFlowBlock *)predecessor_address;

  if (!successor)
    return;
  if (!successor->neighbor_chunks)
    successor->neighbor_chunks = new_pred_chunk();

  SdsSourceNeighborChunk *last = 0;
  for (SdsSourceNeighborChunk *chunk = successor->neighbor_chunks; chunk; chunk = chunk->next) {
    last = chunk;
    for (unsigned int index = 0; index < chunk->count; ++index) {
      if (chunk->neighbors[index] == predecessor)
        return;
    }
  }

  if (last->count >= SDS_NEIGHBORS_PER_CHUNK) {
    last->next = new_pred_chunk();
    last = last->next;
  }
  last->neighbors[last->count++] = predecessor;
}
