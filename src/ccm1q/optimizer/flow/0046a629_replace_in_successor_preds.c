/* 0046a629 replace_in_successor_preds (READ: a2's successors (by a2's exit) get a2 in place of a1 in their predecessor lists (rpl_pred)) */
#include "ccm1q_raw.h"
extern void __cdecl rpl_pred(int, int *, int *) __asm__("FUN_0046a77c");
void __cdecl replace_in_successor_preds(int *old_predecessor, int *new_predecessor) __asm__("FUN_0046a629");

void __cdecl replace_in_successor_preds(int *old_predecessor, int *new_predecessor)
{
  SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)new_predecessor;
  int case_count; // [esp+10h] [ebp-10h]
  int case_index; // [esp+14h] [ebp-Ch]
  SdsSourceBranchTargetChunkCandidate *case_chunk; // [esp+1Ch] [ebp-4h]

  switch ( block->branch_marker_24 )
  {
    case 1:
      rpl_pred((int)block->next, old_predecessor, new_predecessor);
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      rpl_pred((int)block->branch_target_28, old_predecessor, new_predecessor);
      break;
    case 3:
      rpl_pred((int)block->branch_target_28, old_predecessor, new_predecessor);
      rpl_pred((int)block->next, old_predecessor, new_predecessor);
      break;
    case 5:
      rpl_pred((int)block->branch_target_28, old_predecessor, new_predecessor);
      for ( case_chunk = block->branch_table_34->targets_04; case_chunk; case_chunk = case_chunk->next )
      {
        case_count = case_chunk->count;
        for ( case_index = 0; case_count > case_index; ++case_index )
          rpl_pred((int)(&case_chunk->first_target_0c)[2 * case_index], old_predecessor, new_predecessor);
      }
      break;
    default:
      return;
  }
}
