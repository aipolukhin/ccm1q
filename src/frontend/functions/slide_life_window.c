/* Refresh the location before, at and after a statement. */
#include "compiler_abi.h"
#include "flow_lists.h"

SdsSourceBinding *slide_life_window(SdsLifeWindow *window, SdsSourceVariableAnalysis *variable,
                                    unsigned int position, SdsSourceScopeOwner *owner)
{
  if (position) {
    if (window->current.event_index == position - 1)
      window->previous = window->current;
    else
      get_life_info(&window->previous, variable, position - 1, owner, 0);
  } else {
    window->previous.kind = SDS_LIFE_NO_EVENT;
  }

  if (window->next.event_index == position)
    window->current = window->next;
  else
    get_life_info(&window->current, variable, position, owner, window->previous.event);

  return get_life_info(&window->next, variable, position + 1, owner, window->current.event);
}
