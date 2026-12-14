#include "compiler_abi.h"
#include "flow_blocks.h"
#include "driver_diagnostics.h"

extern char str_bb_aire[];
SdsAction *add_label_action_at_head(int destination, unsigned int label_symbol);

void move_deferred_branch_labels(SdsSourceFlowBlock *destination, SdsSourceFlowBlock *source)
{
  const SdsDeferredBranchLabel *label;

  if (!block_ends_in_jump(source) || !source->deferred_branch_labels)
    return;
  if (!destination)
    report_internal_error(str_bb_aire);
  for (label = source->deferred_branch_labels; label; label = label->next)
    add_label_action_at_head((int)destination, (unsigned int)label->symbol);
  source->deferred_branch_labels = 0;
}
