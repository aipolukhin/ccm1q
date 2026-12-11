/* 00443058 mark_reachable (READ: depth-first over the exits' successors (find_block_predecessors' cases), flag 0x200; "bad block exit") */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bad_block_exit[] __asm__("s_bad_block_exit_004a6990");
void __cdecl mark_reachable(_DWORD *block_address) __asm__("FUN_00443058");

void __cdecl mark_reachable(_DWORD *block_address)
{
  SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
  unsigned int case_index; // [esp+10h] [ebp-14h]
  SdsSourceBranchTableCandidate *branch_table; // [esp+14h] [ebp-10h]
  SdsSourceBranchTargetChunkCandidate *case_chunk; // [esp+1Ch] [ebp-8h]

  if ( block_address && (block->flags_04 & 0x200) == 0 )
  {
    block->flags_04 |= 0x200u;
    switch ( block->branch_marker_24 )
    {
      case 1:
        mark_reachable((_DWORD *)block->next);
        break;
      case 2:
      case 4:
      case 6:
      case 7:
        mark_reachable((_DWORD *)block->branch_target_28);
        break;
      case 3:
        mark_reachable((_DWORD *)block->next);
        mark_reachable((_DWORD *)block->branch_target_28);
        break;
      case 5:
        branch_table = block->branch_table_34;
        mark_reachable((_DWORD *)block->branch_target_28);
        for ( case_chunk = branch_table->targets_04; case_chunk; case_chunk = case_chunk->next )
        {
          for ( case_index = 0; (unsigned int)case_chunk->count > case_index; ++case_index )
            mark_reachable((_DWORD *)(&case_chunk->first_target_0c)[2 * case_index]);
        }
        break;
      default:
        ccm_template_error(str_bad_block_exit);
        break;
    }
  }
}
