#include "flow_blocks.h"
#include "options_file.h"

void close_with_labelled_jump(SdsSourceFlowBlock *block, int label_symbol)
{

  end_block_with_pending_jump(block);
  if ( compiler_options.emit_debug_info )
  {
    if ( !compiler_options.limit_debug_info )
    {
      SdsDeferredBranchLabel *label = allocate_block_part_cell();
      block->deferred_branch_labels = label;
      label->next = 0;
      label->symbol = (SdsSymbol *)label_symbol;
    }
  }
}
