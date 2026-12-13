#include "compiler_abi.h"
#include "ir_action_codes.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_bad_block_exit[];
void __cdecl mark_reachable(unsigned int *block_address);

void __cdecl mark_reachable(unsigned int *block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  unsigned int case_index;
  SdsSourceBranchTable *branch_table;
  SdsSourceBranchTargetChunk *case_chunk;

  if ( block_address && (block->flags & 0x200) == 0 )
  {
    block->flags |= 0x200u;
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
            mark_reachable((unsigned int *)(&case_chunk->first_target)[2 * case_index]);
        }
        break;
      default:
        ccm_template_error(str_bad_block_exit);
        break;
    }
  }
}
