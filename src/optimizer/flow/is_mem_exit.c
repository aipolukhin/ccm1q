#include "compiler_abi.h"
#include "ir_action_codes.h"

int ccm_template_error(char *Source);
extern char str_is_mem_exit[];
extern char str_is_mem_exit_2[];
int is_mem_exit(int block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  int target_index;
  SdsSwitchCaseChunk *target_chunk;

  switch ( block->branch_kind )
  {
    case SDS_BRANCH_NONE:
      ccm_template_error(str_is_mem_exit);
      return 0;
    case SDS_BRANCH_FALL_THROUGH:
      if ( !block->next )
      {
        ccm_template_error(str_is_mem_exit_2);
        return 0;
      }
      return (block->next->flags & SDS_BLOCK_MARKED_LOOP_MEMBER) == 0;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      return (block->branch_target->flags & SDS_BLOCK_MARKED_LOOP_MEMBER) == 0;
    case SDS_BRANCH_CONDITIONAL:
      return (block->branch_target->flags & SDS_BLOCK_MARKED_LOOP_MEMBER) == 0
          || block->next && (block->next->flags & SDS_BLOCK_MARKED_LOOP_MEMBER) == 0;
    case SDS_BRANCH_SWITCH:
      if ( (block->branch_target->flags & SDS_BLOCK_MARKED_LOOP_MEMBER) == 0 )
        return 1;
      target_chunk = block->case_table->targets;
      break;
    default:
      return 0;
  }
  while ( target_chunk )
  {
    for ( target_index = 0; (int)target_chunk->count > target_index; ++target_index )
    {
      if ( (target_chunk->entries[target_index].target_block->flags & SDS_BLOCK_MARKED_LOOP_MEMBER) == 0 )
        return 1;
    }
    target_chunk = target_chunk->next;
  }
  return 0;
}
