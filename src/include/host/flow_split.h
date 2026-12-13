#ifndef CCM1Q_FLOW_SPLIT_H
#define CCM1Q_FLOW_SPLIT_H

#include "../compiler_records.h"
#include "ir_action_codes.h"

/* Move the terminal actions and their branch into a freshly initialized block. */
static inline void move_block_tail(SdsSourceFlowBlock *source,
                                   SdsSourceFlowBlock *destination,
                                   SdsAction *first_moved_action,
                                   SdsAction *replacement_tail)
{
  SdsAction *last_kept_action = first_moved_action->previous;
  if ( last_kept_action )
    last_kept_action->next = replacement_tail;
  else
    source->first_action = replacement_tail;
  replacement_tail->previous = last_kept_action;
  destination->last_action = source->last_action;
  source->last_action = replacement_tail;
  first_moved_action->previous = 0;
  destination->first_action = first_moved_action;

  destination->branch_kind = source->branch_kind;
  source->branch_kind = SDS_BRANCH_FALL_THROUGH;
  destination->branch_target = source->branch_target;
  destination->deferred_branch_labels = source->deferred_branch_labels;
  destination->branch_expression = source->branch_expression;
  destination->case_table = source->case_table;
}

#endif
