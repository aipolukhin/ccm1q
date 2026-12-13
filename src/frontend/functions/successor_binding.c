#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);

SdsSourceBinding *successor_binding(const SdsSourceFlowBlock *block, const SdsSourceStatement *statement,
                                    SdsSourceScopeOwner *owner)
{
  if (statement->next)
    return find_binding_at(owner, statement->next->statement_index, 1);

  SdsSourceBinding *binding;
  switch (block->branch_kind) {
    case SDS_BRANCH_FALL_THROUGH:
      return binding_or_lookup(block->next, owner, 0);
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      return binding_or_lookup(block->branch_target, owner, 0);
    case SDS_BRANCH_CONDITIONAL:
      binding = binding_or_lookup(block->branch_target, owner, 0);
      return binding_or_lookup(block->next, owner, binding);
    case SDS_BRANCH_SWITCH:
      binding = binding_or_lookup(block->branch_target, owner, 0);
      for (const SdsSwitchCaseChunk *chunk = block->case_table->targets;
           !binding && chunk; chunk = chunk->next) {
        for (unsigned int i = 0; !binding && i < chunk->count; ++i)
          binding = binding_or_lookup(chunk->entries[i].target_block, owner, 0);
      }
      return binding;
    case SDS_BRANCH_NONE:
    default:
      return 0;
  }
}
