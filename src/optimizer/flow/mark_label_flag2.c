#include "compiler_abi.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"

void mark_label_flag2(SdsSourceFlowBlock *block, const SdsSourceStatement *definition)
{
  const SdsAction *first = definition->action_or_context;
  for (SdsAction *action = first->next; action; action = action->next) {
    if (action->kind == SDS_ACTION_BLOCK_TAIL)
      return;
    if (action->kind == SDS_ACTION_SOURCE_LABEL && action->source_label->label_source_position) {
      action->flags |= SDS_ACTION_FOLD;
      block->flags |= SDS_BLOCK_FOLDED_EXIT;
      return;
    }
  }
}
