#include "compiler_abi.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

extern unsigned int statement_count;
SdsEventHandleRecord *get_act_handle(unsigned int event_index);

void set_record_event(SdsSourceLocationRecord *record, unsigned int position)
{
  int at_function_end = position == statement_count;
  if (at_function_end)
    position = statement_count - 1;

  record->event_position = position;
  const SdsAction *action = (const SdsAction *)get_act_handle(position)->action_boundary;
  record->source_label = action->emission_label;
  record->flags &= ~SDS_SYMBOL_SOURCE_LABEL;
  if (action->flags & SDS_ACTION_DEBUG_SYMBOL)
    record->flags |= SDS_SYMBOL_SOURCE_LABEL;
  if (at_function_end)
    record->flags |= SDS_LOCATION_FUNCTION_END;
}
