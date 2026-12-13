#include "compiler_abi.h"
#include "ir_action_codes.h"
extern unsigned int *__cdecl free_pred_chunk(unsigned int *chunk);
extern void __cdecl add_predecessor(int successor_block, int predecessor_block);
unsigned int *__cdecl find_block_predecessors(unsigned int *first_block);

unsigned int *__cdecl find_block_predecessors(unsigned int *first_block)
{
  int case_count;
  int case_index;
  SdsSourceBranchTargetChunk *case_chunk;
  SdsSourceNeighborChunk *following_chunk;
  SdsSourceNeighborChunk *old_chunk;
  SdsSourceFlowBlock *block_to_clear;
  SdsSourceFlowBlock *predecessor;

  for ( block_to_clear = (SdsSourceFlowBlock *)first_block; block_to_clear; block_to_clear = block_to_clear->next )
  {
    for ( old_chunk = block_to_clear->neighbor_chunks; old_chunk; old_chunk = following_chunk )
    {
      following_chunk = old_chunk->next;
      free_pred_chunk((unsigned int *)old_chunk);
    }
    block_to_clear->neighbor_chunks = 0;
  }
  for ( predecessor = (SdsSourceFlowBlock *)first_block; predecessor; predecessor = predecessor->next )
  {
    switch ( predecessor->branch_kind )
    {
      case SDS_BRANCH_FALL_THROUGH:
        add_predecessor((int)predecessor->next, (int)predecessor);
        break;
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_RETURN_MEMORY:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        add_predecessor((int)predecessor->branch_target, (int)predecessor);
        break;
      case SDS_BRANCH_CONDITIONAL:
        add_predecessor((int)predecessor->branch_target, (int)predecessor);
        add_predecessor((int)predecessor->next, (int)predecessor);
        break;
      case SDS_BRANCH_SWITCH:
        add_predecessor((int)predecessor->branch_target, (int)predecessor);
        for ( case_chunk = predecessor->case_table->targets; case_chunk; case_chunk = case_chunk->next )
        {
          case_count = case_chunk->count;
          for ( case_index = 0; case_count > case_index; ++case_index )
            add_predecessor((int)(&case_chunk->first_target)[2 * case_index], (int)predecessor);
        }
        break;
      default:
        break;
    }
  }
  return 0;
}
