/* Transfer or discard labels when folding blocks. */
#include "compiler_abi.h"
#include "flow_blocks.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

extern char str_bb_aire[];
SdsAction *add_label_action_at_head(int destination, unsigned int label_symbol);
unsigned int *unlink_action(int, int *);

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

void drop_label_actions(SdsSourceFlowBlock *block)
{
  SdsSymbol *label_symbol;
  SdsAction *next_action;
  SdsAction *action;

  for (action = block->first_action; action; action = next_action)
  {
    next_action = action->next;
    if ( action->kind == SDS_ACTION_SOURCE_LABEL )
    {
      label_symbol = action->source_label;
      if ( label_symbol->record_class == SDS_SYMBOL_USER_LABEL )
      {
        label_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
        unlink_action((int)block, (int *)action);
      }
      else
      {
        label_symbol->saved_token_position = 0;
      }
    }
  }
}

void clear_folded_exit_action(SdsSourceFlowBlock *block)
{
  SdsAction *action;

  if (!(block->flags & SDS_BLOCK_FOLDED_EXIT))
    return;
  for (action = block->first_action; action; action = action->next) {
    if (action->flags & SDS_ACTION_FOLD) {
      action->flags &= ~SDS_ACTION_FOLD;
      return;
    }
  }
}
