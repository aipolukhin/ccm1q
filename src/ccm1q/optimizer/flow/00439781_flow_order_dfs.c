/* 00439781 flow_order_dfs (READ: blocks marked 0x100 and appended in postorder) */
#include "ccm1q_raw.h"
extern struct SdsSourceFlowBlockCandidate *__cdecl ccm1q_flow_append(struct SdsSourceFlowBlockCandidate *) __asm__("FUN_00439719");
void __cdecl flow_order_dfs(struct SdsSourceFlowBlockCandidate *block) __asm__("FUN_00439781");

void __cdecl flow_order_dfs(struct SdsSourceFlowBlockCandidate *block)
{
  int case_count; // [esp+10h] [ebp-14h]
  int case_index; // [esp+14h] [ebp-10h]
  SdsSourceBranchTargetChunkCandidate *case_chunk; // [esp+1Ch] [ebp-8h]

  if ( block && (block->flags_04 & 0x100) == 0 )
  {
    block->flags_04 |= 0x100u;
    switch ( block->branch_marker_24 )
    {
      case 1u:
        flow_order_dfs(block->next);
        break;
      case 2u:
      case 4u:
      case 6u:
      case 7u:
        flow_order_dfs(block->branch_target_28);
        break;
      case 3u:
        flow_order_dfs(block->branch_target_28);
        flow_order_dfs(block->next);
        break;
      case 5u:
        flow_order_dfs(block->branch_target_28);
        for ( case_chunk = block->branch_table_34->targets_04; case_chunk; case_chunk = case_chunk->next )
        {
          case_count = case_chunk->count;
          for ( case_index = 0; case_count > case_index; ++case_index )
            flow_order_dfs(*(&case_chunk->first_target_0c + 2 * case_index));
        }
        break;
      default:
        break;
    }
    ccm1q_flow_append(block);
  }
}
