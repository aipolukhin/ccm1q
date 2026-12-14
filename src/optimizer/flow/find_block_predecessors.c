#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

void find_block_predecessors(SdsSourceFlowBlock *first_block)
{
  int case_count;
  int case_index;
  SdsSwitchCaseChunk *case_chunk;
  SdsSourceNeighborChunk *following_chunk;
  SdsSourceNeighborChunk *old_chunk;
  SdsSourceFlowBlock *block_to_clear;
  SdsSourceFlowBlock *predecessor;

  for ( block_to_clear = first_block; block_to_clear; block_to_clear = block_to_clear->next )
  {
    for ( old_chunk = block_to_clear->neighbor_chunks; old_chunk; old_chunk = following_chunk )
    {
      following_chunk = old_chunk->next;
      free_pred_chunk(old_chunk);
    }
    block_to_clear->neighbor_chunks = 0;
  }
  for ( predecessor = first_block; predecessor; predecessor = predecessor->next )
  {
    switch ( predecessor->branch_kind )
    {
      case SDS_BRANCH_FALL_THROUGH:
        add_predecessor(predecessor->next, predecessor);
        break;
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_RETURN_MEMORY:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        add_predecessor(predecessor->branch_target, predecessor);
        break;
      case SDS_BRANCH_CONDITIONAL:
        add_predecessor(predecessor->branch_target, predecessor);
        add_predecessor(predecessor->next, predecessor);
        break;
      case SDS_BRANCH_SWITCH:
        add_predecessor(predecessor->branch_target, predecessor);
        for ( case_chunk = predecessor->case_table->targets; case_chunk; case_chunk = case_chunk->next )
        {
          case_count = case_chunk->count;
          for ( case_index = 0; case_count > case_index; ++case_index )
            add_predecessor(case_chunk->entries[case_index].target_block, predecessor);
        }
        break;
      default:
        break;
    }
  }
}
