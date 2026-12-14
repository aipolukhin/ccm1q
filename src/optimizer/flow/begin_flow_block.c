#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

extern char str_bb_beg[];

SdsSourceFlowBlock *begin_flow_block(void)
{
  if ( current_block->flags & SDS_BLOCK_ENDED )
  {
    SdsSourceFlowBlock *successor = new_block();
    switch ( current_block->branch_kind )
    {
      case SDS_BRANCH_NONE:
        report_internal_error(str_bb_beg);
        break;
      case SDS_BRANCH_FALL_THROUGH:
      case SDS_BRANCH_CONDITIONAL:
        successor->flags = SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
        break;
      default:
        break;
    }
    successor->next = current_block->next;
    current_block->next = successor;
    current_block = successor;
  }
  return current_block;
}
