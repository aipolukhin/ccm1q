#include "compiler_abi.h"
#include "dominator_links.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"

extern char str_build_dom_branch[];
void build_dom_branch(SdsSourceFlowBlock *block)
{
  const SdsSwitchCaseChunk *chunk;
  unsigned int target_at;

  switch ( block->branch_kind )
  {
    case SDS_BRANCH_NONE:
      break;
    case SDS_BRANCH_FALL_THROUGH:
      if ( block->next )
        attach_dom_block(block, block->next);
      break;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      attach_dom_block(block, block->branch_target);
      break;
    case SDS_BRANCH_CONDITIONAL:
      attach_dom_block(block, block->next);
      attach_dom_block(block, block->branch_target);
      break;
    case SDS_BRANCH_SWITCH:
      attach_dom_block(block, block->branch_target);
      for (chunk = block->case_table->targets; chunk; chunk = chunk->next) {
        for (target_at = 0; target_at < chunk->count; ++target_at)
          attach_dom_block(block, chunk->entries[target_at].target_block);
      }
      break;
    default:
      report_internal_error(str_build_dom_branch);
  }
}
