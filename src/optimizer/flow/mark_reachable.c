#include "compiler_abi.h"
#include "ir_action_codes.h"

int ccm_template_error(char *Source);
extern char str_bad_block_exit[];
void mark_reachable(unsigned int *block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  unsigned int case_index;
  SdsSourceBranchTable *branch_table;
  SdsSwitchCaseChunk *case_chunk;

  if ( block_address && (block->flags & SDS_BLOCK_REACHABLE) == 0 )
  {
    block->flags |= SDS_BLOCK_REACHABLE;
    switch ( block->branch_kind )
    {
      case SDS_BRANCH_FALL_THROUGH:
        mark_reachable((unsigned int *)block->next);
        break;
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_RETURN_MEMORY:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        mark_reachable((unsigned int *)block->branch_target);
        break;
      case SDS_BRANCH_CONDITIONAL:
        mark_reachable((unsigned int *)block->next);
        mark_reachable((unsigned int *)block->branch_target);
        break;
      case SDS_BRANCH_SWITCH:
        branch_table = block->case_table;
        mark_reachable((unsigned int *)block->branch_target);
        for ( case_chunk = branch_table->targets; case_chunk; case_chunk = case_chunk->next )
        {
          for ( case_index = 0; (unsigned int)case_chunk->count > case_index; ++case_index )
            mark_reachable((unsigned int *)case_chunk->entries[case_index].target_block);
        }
        break;
      default:
        ccm_template_error(str_bad_block_exit);
        break;
    }
  }
}
