#include "flow_blocks.h"
#include "options_file.h"

int ccm1q_record_existing(int jump_block);
int close_with_labelled_jump(int jump_block, int label_symbol)
{
  int result;
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)jump_block;

  ccm1q_record_existing(jump_block);
  result = compiler_options.emit_debug_info;
  if ( compiler_options.emit_debug_info )
  {
    result = compiler_options.limit_debug_info;
    if ( !compiler_options.limit_debug_info )
    {
      SdsDeferredBranchLabel *label = allocate_block_part_cell();
      block->deferred_branch_labels = label;
      label->next = 0;
      label->symbol = (SdsSymbol *)label_symbol;
      return label_symbol;
    }
  }
  return result;
}
