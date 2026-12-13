#include "compiler_abi.h"
#include "ir_action_codes.h"
extern void __cdecl rpl_pred(int, int *, int *);
void __cdecl replace_in_successor_preds(int *old_predecessor, int *new_predecessor);

void __cdecl replace_in_successor_preds(int *old_predecessor, int *new_predecessor)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)new_predecessor;
  int case_count;
  int case_index;
  SdsSourceBranchTargetChunk *case_chunk;

  switch ( block->branch_kind )
  {
    case SDS_BRANCH_FALL_THROUGH:
      rpl_pred((int)block->next, old_predecessor, new_predecessor);
      break;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      rpl_pred((int)block->branch_target, old_predecessor, new_predecessor);
      break;
    case SDS_BRANCH_CONDITIONAL:
      rpl_pred((int)block->branch_target, old_predecessor, new_predecessor);
      rpl_pred((int)block->next, old_predecessor, new_predecessor);
      break;
    case SDS_BRANCH_SWITCH:
      rpl_pred((int)block->branch_target, old_predecessor, new_predecessor);
      for ( case_chunk = block->case_table->targets; case_chunk; case_chunk = case_chunk->next )
      {
        case_count = case_chunk->count;
        for ( case_index = 0; case_count > case_index; ++case_index )
          rpl_pred((int)(&case_chunk->first_target)[2 * case_index], old_predecessor, new_predecessor);
      }
      break;
    default:
      return;
  }
}
