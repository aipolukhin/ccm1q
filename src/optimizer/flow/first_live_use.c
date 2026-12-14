/* Find the first use linked to a statement and marked live. */
#include "compiler_abi.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"

const SdsSourceUseRecord *first_live_use(const SdsSourceStatement *definition)
{
  const SdsSourceFlowBlock *block = definition->owner_block;
  if (!definition->next && block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION)
    return 0;
  for (const SdsSourceUseRecord *use = definition->first_use; use; use = use->next) {
    if (!use->alias_class && use->owner_identity && use->definition_count)
      return use;
  }
  return 0;
}
