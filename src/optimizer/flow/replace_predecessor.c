#include "compiler_abi.h"
#include "flow_blocks.h"
#include "driver_diagnostics.h"

extern char str_rpl_pred[];
extern char str_rpl_pred_not_found[];
void replace_predecessor(SdsSourceFlowBlock *block, SdsSourceFlowBlock *old_predecessor,
              SdsSourceFlowBlock *new_predecessor)
{
  if ( block )
  {
    if ( !block->neighbor_chunks )
      report_internal_error(str_rpl_pred);
    for ( SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next )
    {
      for ( unsigned int entry_index = 0; entry_index < chunk->count; ++entry_index )
      {
        if ( old_predecessor == chunk->neighbors[entry_index] )
        {
          chunk->neighbors[entry_index] = new_predecessor;
          return;
        }
      }
    }
    report_internal_error(str_rpl_pred_not_found);
  }
}
