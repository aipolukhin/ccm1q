#include "compiler_abi.h"
#include "ir_action_codes.h"

int new_block(void);
int ccm_template_error(char *source);
extern char str_bb_beg[];
extern SdsSourceFlowBlock *current_block;

int bb_beg(void)
{
  if ( current_block->flags & SDS_BLOCK_ENDED )
  {
    SdsSourceFlowBlock *successor = (SdsSourceFlowBlock *)new_block();
    switch ( current_block->branch_kind )
    {
      case SDS_BRANCH_NONE:
        ccm_template_error(str_bb_beg);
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
  return (int)current_block;
}
