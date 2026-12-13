#include "compiler_abi.h"
#include "ir_action_codes.h"
extern unsigned int __cdecl attach_dom_block(SdsSourceFlowBlock *first, SdsSourceFlowBlock *second);
extern int __cdecl ccm_template_error(char *Source);
extern char str_build_dom_branch[];
int __cdecl build_dom_branch(SdsSourceFlowBlock *block);

int __cdecl build_dom_branch(SdsSourceFlowBlock *block)
{
  int result;
  unsigned int target_count;
  unsigned int target_at;
  int *target_chunk;

  result = block->branch_kind;
  switch ( block->branch_kind )
  {
    case SDS_BRANCH_NONE:
      return result;
    case SDS_BRANCH_FALL_THROUGH:
      result = (int)block;
      if ( block->next )
        result = attach_dom_block(block, block->next);
      break;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      result = attach_dom_block(block, block->branch_target);
      break;
    case SDS_BRANCH_CONDITIONAL:
      attach_dom_block(block, block->next);
      result = attach_dom_block(block, block->branch_target);
      break;
    case SDS_BRANCH_SWITCH:
      attach_dom_block(block, block->branch_target);
      result = (int)block->case_table->targets;
      for ( target_chunk = (int *)result; target_chunk; target_chunk = (int *)*target_chunk )
      {
        target_count = target_chunk[1];
        for ( target_at = 0; target_count > target_at; ++target_at )
          attach_dom_block(block, (SdsSourceFlowBlock *)target_chunk[2 * target_at + 3]);
        result = *target_chunk;
      }
      break;
    default:
      result = ccm_template_error(str_build_dom_branch);
      break;
  }
  return result;
}
