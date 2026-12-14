#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_sub_pred[];
extern char str_sub_pred_not_found[];

void sub_pred(int block_address, int predecessor_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  SdsSourceFlowBlock *predecessor = (SdsSourceFlowBlock *)predecessor_address;

  if (!block)
    return;
  if (!block->neighbor_chunks)
    report_internal_error(str_sub_pred);

  for (SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next) {
    for (unsigned int index = 0; index < chunk->count; ++index) {
      if (chunk->neighbors[index] == predecessor) {
        chunk->neighbors[index] = chunk->neighbors[--chunk->count];
        return;
      }
    }
  }
  report_internal_error(str_sub_pred_not_found);
}
