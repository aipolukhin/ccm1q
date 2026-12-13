#include "compiler_abi.h"
#include "ir_action_codes.h"
extern struct SdsSourceFlowBlock *__cdecl ccm1q_flow_append(struct SdsSourceFlowBlock *);
void __cdecl flow_order_dfs(struct SdsSourceFlowBlock *block);

void __cdecl flow_order_dfs(struct SdsSourceFlowBlock *block)
{
  int case_count;
  int case_index;
  SdsSourceBranchTargetChunk *case_chunk;

  if ( block && (block->flags & 0x100) == 0 )
  {
    block->flags |= 0x100u;
    switch ( block->branch_kind )
    {
      case SDS_BRANCH_FALL_THROUGH:
        flow_order_dfs(block->next);
        break;
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_RETURN_MEMORY:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        flow_order_dfs(block->branch_target);
        break;
      case SDS_BRANCH_CONDITIONAL:
        flow_order_dfs(block->branch_target);
        flow_order_dfs(block->next);
        break;
      case SDS_BRANCH_SWITCH:
        flow_order_dfs(block->branch_target);
        for ( case_chunk = block->case_table->targets; case_chunk; case_chunk = case_chunk->next )
        {
          case_count = case_chunk->count;
          for ( case_index = 0; case_count > case_index; ++case_index )
            flow_order_dfs(*(&case_chunk->first_target + 2 * case_index));
        }
        break;
      default:
        break;
    }
    ccm1q_flow_append(block);
  }
}
