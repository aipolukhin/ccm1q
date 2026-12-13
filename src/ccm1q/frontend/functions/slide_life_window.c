/* Refresh the life records before, at and after a statement. */
#include "compiler_abi.h"
#include "flow_lists.h"

extern SdsSourceBinding *__cdecl get_life_info(unsigned int *life_info, int **event_list,
    unsigned int bitmap_position, SdsSourceScopeOwner *owner, int *start_event);
SdsSourceBinding *__cdecl slide_life_window(SdsLifeWindow *window, int **event_list,
    unsigned int bitmap_position, SdsSourceScopeOwner *owner);

SdsSourceBinding *__cdecl slide_life_window(SdsLifeWindow *window, int **event_list,
    unsigned int bitmap_position, SdsSourceScopeOwner *owner)
{
    if (bitmap_position)
    {
        if (window->current.event_index == bitmap_position - 1)
            window->previous = window->current;
        else
            get_life_info((unsigned int *)&window->previous, event_list, bitmap_position - 1, owner, 0);
    }
    else
        window->previous.kind = 1;

    if (window->next.event_index == bitmap_position)
        window->current = window->next;
    else
        get_life_info((unsigned int *)&window->current, event_list, bitmap_position, owner, (int *)window->previous.action);

    return get_life_info((unsigned int *)&window->next, event_list, bitmap_position + 1, owner, (int *)window->current.action);
}
