#include "compiler_abi.h"
#include "ir_action_codes.h"
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern int __cdecl list_contains(unsigned int *, int);
extern int ccm1q_ref_membership;
int __cdecl successor_has_bit(int block_address, unsigned int membership_index);

int __cdecl successor_has_bit(int block_address, unsigned int membership_index)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  int target_count;
  int target_index;
  SdsSourceBranchTargetChunk *target_chunk;
  int has_live_successor;
  SdsSourceFlowBlock *next_block;
  SdsSourceFlowBlock *target_block;
  SdsSourceFlowBlock *branch_block;
  SdsSourceFlowBlock *fallthrough_block;
  SdsSourceFlowBlock *default_block;
  SdsSourceFlowBlock *case_block;

  has_live_successor = 0;
  switch ( block->branch_kind )
  {
    case SDS_BRANCH_FALL_THROUGH:
      next_block = block->next;
      if ( !list_contains((unsigned int *)ccm1q_ref_membership, (int)block->next) )
        has_live_successor = bv_test((unsigned int *)next_block->live_in, membership_index);
      break;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      target_block = block->branch_target;
      has_live_successor = !list_contains((unsigned int *)ccm1q_ref_membership, (int)target_block) && bv_test((unsigned int *)target_block->live_in, membership_index);
      break;
    case SDS_BRANCH_CONDITIONAL:
      branch_block = block->branch_target;
      has_live_successor = !list_contains((unsigned int *)ccm1q_ref_membership, (int)branch_block) && bv_test((unsigned int *)branch_block->live_in, membership_index);
      if ( !has_live_successor )
      {
        fallthrough_block = block->next;
        has_live_successor = !list_contains((unsigned int *)ccm1q_ref_membership, (int)block->next) && bv_test((unsigned int *)fallthrough_block->live_in, membership_index);
      }
      break;
    case SDS_BRANCH_SWITCH:
      default_block = block->branch_target;
      has_live_successor = !list_contains((unsigned int *)ccm1q_ref_membership, (int)default_block) && bv_test((unsigned int *)default_block->live_in, membership_index);
      for ( target_chunk = block->case_table->targets; !has_live_successor && target_chunk; target_chunk = target_chunk->next )
      {
        target_count = target_chunk->count;
        for ( target_index = 0; !has_live_successor && target_count > target_index; ++target_index )
        {
          case_block = *(&target_chunk->first_target + 2 * target_index);
          has_live_successor = !list_contains((unsigned int *)ccm1q_ref_membership, (int)case_block) && bv_test((unsigned int *)case_block->live_in, membership_index);
        }
      }
      break;
    default:
      return has_live_successor;
  }
  return has_live_successor;
}
