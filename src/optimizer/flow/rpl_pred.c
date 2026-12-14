#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_rpl_pred[];
extern char str_rpl_pred_not_found[];
void rpl_pred(int block_address, int *old_predecessor, int *new_predecessor)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;

  if ( block )
  {
    if ( !block->neighbor_chunks )
      ccm_template_error(str_rpl_pred);
    for ( SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next )
    {
      for ( unsigned int entry_index = 0; entry_index < chunk->count; ++entry_index )
      {
        if ( (SdsSourceFlowBlock *)old_predecessor == chunk->neighbors[entry_index] )
        {
          chunk->neighbors[entry_index] = (SdsSourceFlowBlock *)new_predecessor;
          return;
        }
      }
    }
    ccm_template_error(str_rpl_pred_not_found);
  }
}
