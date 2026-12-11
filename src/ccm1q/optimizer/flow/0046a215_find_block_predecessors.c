/* 0046a215 find_block_predecessors (BINARY_TAG: the only call in analyze_flow's phase "Finding Block Predecessors") */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl free_pred_chunk(_DWORD *chunk) __asm__("FUN_0046a3d5");
extern void __cdecl add_predecessor(int successor_block, int predecessor_block) __asm__("FUN_0046a3f2");
_DWORD *__cdecl find_block_predecessors(_DWORD *first_block) __asm__("FUN_0046a215");

_DWORD *__cdecl find_block_predecessors(_DWORD *first_block)
{
  int case_count; // [esp+10h] [ebp-1Ch]
  int case_index; // [esp+14h] [ebp-18h]
  SdsSourceBranchTargetChunkCandidate *case_chunk; // [esp+1Ch] [ebp-10h]
  SdsSourceNeighborChunkCandidate *following_chunk; // [esp+20h] [ebp-Ch]
  SdsSourceNeighborChunkCandidate *old_chunk; // [esp+24h] [ebp-8h]
  SdsSourceFlowBlockCandidate *block_to_clear; // [esp+28h] [ebp-4h]
  SdsSourceFlowBlockCandidate *predecessor; // [esp+28h] [ebp-4h]

  for ( block_to_clear = (SdsSourceFlowBlockCandidate *)first_block; block_to_clear; block_to_clear = block_to_clear->next )
  {
    for ( old_chunk = block_to_clear->neighbor_chunks_60; old_chunk; old_chunk = following_chunk )
    {
      following_chunk = old_chunk->next;
      free_pred_chunk((_DWORD *)old_chunk);
    }
    block_to_clear->neighbor_chunks_60 = nullptr;
  }
  for ( predecessor = (SdsSourceFlowBlockCandidate *)first_block; predecessor; predecessor = predecessor->next )
  {
    switch ( predecessor->branch_marker_24 )
    {
      case 1:
        add_predecessor((int)predecessor->next, (int)predecessor);
        break;
      case 2:
      case 4:
      case 6:
      case 7:
        add_predecessor((int)predecessor->branch_target_28, (int)predecessor);
        break;
      case 3:
        add_predecessor((int)predecessor->branch_target_28, (int)predecessor);
        add_predecessor((int)predecessor->next, (int)predecessor);
        break;
      case 5:
        add_predecessor((int)predecessor->branch_target_28, (int)predecessor);
        for ( case_chunk = predecessor->branch_table_34->targets_04; case_chunk; case_chunk = case_chunk->next )
        {
          case_count = case_chunk->count;
          for ( case_index = 0; case_count > case_index; ++case_index )
            add_predecessor((int)(&case_chunk->first_target_0c)[2 * case_index], (int)predecessor);
        }
        break;
      default:
        break;
    }
  }
  return nullptr;
}
