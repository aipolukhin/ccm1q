/* 0045694e successor_has_bit (READ: a successor off the current list with the bit) */
#include "ccm1q_raw.h"
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern int __cdecl list_contains(_DWORD *a1, int a2) __asm__("FUN_00453dc3");
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
BOOL __cdecl successor_has_bit(int block_address, unsigned int membership_index) __asm__("FUN_0045694e");

BOOL __cdecl successor_has_bit(int block_address, unsigned int membership_index)
{
  SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
  int target_count; // [esp+10h] [ebp-18h]
  int target_index; // [esp+14h] [ebp-14h]
  SdsSourceBranchTargetChunkCandidate *target_chunk; // [esp+1Ch] [ebp-Ch]
  BOOL has_live_successor; // [esp+20h] [ebp-8h]
  SdsSourceFlowBlockCandidate *next_block; // [esp+24h] [ebp-4h]
  SdsSourceFlowBlockCandidate *target_block; // [esp+24h] [ebp-4h]
  SdsSourceFlowBlockCandidate *branch_block; // [esp+24h] [ebp-4h]
  SdsSourceFlowBlockCandidate *fallthrough_block; // [esp+24h] [ebp-4h]
  SdsSourceFlowBlockCandidate *default_block; // [esp+24h] [ebp-4h]
  SdsSourceFlowBlockCandidate *case_block; // [esp+24h] [ebp-4h]

  has_live_successor = 0;
  switch ( block->branch_marker_24 )
  {
    case 1:
      next_block = block->next;
      if ( !list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)block->next) )
        has_live_successor = bv_test((_DWORD *)next_block->variable_in_74, membership_index);
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      target_block = block->branch_target_28;
      has_live_successor = !list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)target_block) && bv_test((_DWORD *)target_block->variable_in_74, membership_index);
      break;
    case 3:
      branch_block = block->branch_target_28;
      has_live_successor = !list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)branch_block) && bv_test((_DWORD *)branch_block->variable_in_74, membership_index);
      if ( !has_live_successor )
      {
        fallthrough_block = block->next;
        has_live_successor = !list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)block->next) && bv_test((_DWORD *)fallthrough_block->variable_in_74, membership_index);
      }
      break;
    case 5:
      default_block = block->branch_target_28;
      has_live_successor = !list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)default_block) && bv_test((_DWORD *)default_block->variable_in_74, membership_index);
      for ( target_chunk = block->branch_table_34->targets_04; !has_live_successor && target_chunk; target_chunk = target_chunk->next )
      {
        target_count = target_chunk->count;
        for ( target_index = 0; !has_live_successor && target_count > target_index; ++target_index )
        {
          case_block = *(&target_chunk->first_target_0c + 2 * target_index);
          has_live_successor = !list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)case_block) && bv_test((_DWORD *)case_block->variable_in_74, membership_index);
        }
      }
      break;
    default:
      return has_live_successor;
  }
  return has_live_successor;
}
