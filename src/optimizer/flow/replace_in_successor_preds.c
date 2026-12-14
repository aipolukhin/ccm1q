#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

void replace_in_successor_preds(SdsSourceFlowBlock *old_predecessor, SdsSourceFlowBlock *new_predecessor)
{
  SdsSourceFlowBlock *block = new_predecessor;
  int case_count;
  int case_index;
  SdsSwitchCaseChunk *case_chunk;

  switch ( block->branch_kind )
  {
    case SDS_BRANCH_FALL_THROUGH:
      replace_predecessor(block->next, old_predecessor, new_predecessor);
      break;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      replace_predecessor(block->branch_target, old_predecessor, new_predecessor);
      break;
    case SDS_BRANCH_CONDITIONAL:
      replace_predecessor(block->branch_target, old_predecessor, new_predecessor);
      replace_predecessor(block->next, old_predecessor, new_predecessor);
      break;
    case SDS_BRANCH_SWITCH:
      replace_predecessor(block->branch_target, old_predecessor, new_predecessor);
      for ( case_chunk = block->case_table->targets; case_chunk; case_chunk = case_chunk->next )
      {
        case_count = case_chunk->count;
        for ( case_index = 0; case_count > case_index; ++case_index )
          replace_predecessor(case_chunk->entries[case_index].target_block, old_predecessor, new_predecessor);
      }
      break;
    default:
      return;
  }
}
