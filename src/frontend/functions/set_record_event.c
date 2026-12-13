#include "compiler_abi.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

extern unsigned int statement_count;
SdsEventHandleRecord *get_act_handle(unsigned int event_index);

void *set_record_event(SdsSourceLocationRecord *record, unsigned int position)
{
  int at_function_end = position == statement_count;
  if (at_function_end)
    position = statement_count - 1;

  record->event_position = position;
  SdsAction **action_boundary = get_act_handle(position)->action_boundary;
  record->source_label = (unsigned int)action_boundary[4];
  record->flags &= ~SDS_SYMBOL_SOURCE_LABEL;
  void *result = action_boundary;
  if ((unsigned char)action_boundary[5] & 1) {
    record->flags |= SDS_SYMBOL_SOURCE_LABEL;
    result = record;
  }
  if (at_function_end) {
    record->flags |= SDS_LOCATION_FUNCTION_END;
    result = record;
  }
  return result;
}
