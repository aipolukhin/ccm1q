#include "compiler_abi.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int position, int list_selector);
int ccm_template_error(char *message);
extern char str_get_life_info[];
extern char str_get_life_info_2[];
extern unsigned int statement_count;

SdsSourceBinding *get_life_info(SdsLifeInfo *info, SdsSourceVariableAnalysis *variable,
                                unsigned int position, SdsSourceScopeOwner *owner,
                                SdsSourceLocationRecord *start)
{
  SdsSourceLocationRecord *event = start ? start : variable->location_records;

  info->variable = variable;
  info->event_index = position;
  info->event = 0;
  if (position < statement_count) {
    while (event && event->record_class == SDS_SYMBOL_OBJECT_PIECE && event->event_position < position)
      event = event->next;
    if (!event || event->record_class != SDS_SYMBOL_OBJECT_PIECE || event->event_position != position) {
      info->kind = SDS_LIFE_NO_EVENT;
      return (SdsSourceBinding *)info;
    }

    unsigned int location_kind = (event->packed_location >> SDS_LOCATION_KIND_SHIFT) & SDS_LOCATION_KIND_MASK;
    if (location_kind > 2)
      return (SdsSourceBinding *)ccm_template_error(str_get_life_info);
    info->event = event;
    if (location_kind) {
      info->kind = SDS_LIFE_HAS_LOCATION;
      info->binding = find_binding_at(owner, position, 1);
      return info->binding;
    }
    info->kind = SDS_LIFE_LOCATION_END;
    return (SdsSourceBinding *)event;
  }

  while (event && event->next && event->next->record_class == SDS_SYMBOL_OBJECT_PIECE)
    event = event->next;
  if (!event || !event->next)
    ccm_template_error(str_get_life_info_2);
  if (event && event->event_position == statement_count - 1 && (event->flags & SDS_LOCATION_FUNCTION_END))
    info->kind = SDS_LIFE_MARKED_FUNCTION_END;
  else
    info->kind = SDS_LIFE_PAST_FUNCTION_END;
  return (SdsSourceBinding *)info;
}
