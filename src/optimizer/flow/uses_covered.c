#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

extern SdsFlowList invariant_queue;
extern SdsLoopRecord *current_invariant_loop;
int bv_test(unsigned int *, unsigned int);

int uses_covered(const SdsSourceStatement *definition)
{
  const SdsSourceFlowBlock *block = definition->owner_block;
  if (!definition->next && block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION)
    return 1;

  for (const SdsSourceUseRecord *use = definition->first_use; use; use = use->next) {
    if (use->alias_class || !use->owner_identity || use->definition_count)
      continue;

    const SdsSourceScopeOwner *owner = use->owner_identity;
    for (const SdsSourceRelatedRecord *record = owner->related_records; record; record = record->next) {
      if (record->is_free ||
          !list_contains(current_invariant_loop, (const SdsSourceFlowBlock *)record->saved_context_value) ||
          !bv_test((unsigned int *)definition->reaching_definitions_in, record->record_index))
        continue;

      const SdsInvariantWorkItem *item = (const SdsInvariantWorkItem *)invariant_queue.head;
      while (item && record->current_context != &item->statement)
        item = item->next;
      if (!item)
        return 0;
    }
  }
  return 1;
}
