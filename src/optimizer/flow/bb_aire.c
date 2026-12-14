#include "compiler_abi.h"

int block_ends_in_jump(int destination_block);
int ccm_template_error(char *Source);
extern char str_bb_aire[];
SdsAction *add_label_action_at_head(int destination_block, unsigned int source_block);
int bb_aire(int destination_block, int source_block)
{
  int result;
  SdsSourceFlowBlock *source = (SdsSourceFlowBlock *)source_block;

  result = block_ends_in_jump(source_block);
  if ( result )
  {
    result = source_block;
    if ( source->deferred_branch_labels )
    {
      if ( !destination_block )
        ccm_template_error(str_bb_aire);
      for ( const SdsDeferredBranchLabel *label = source->deferred_branch_labels; label; label = label->next )
        add_label_action_at_head(destination_block, (unsigned int)label->symbol);
      source->deferred_branch_labels = 0;
      return source_block;
    }
  }
  return result;
}
