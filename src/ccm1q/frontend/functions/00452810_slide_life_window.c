/* 00452810. Refresh the life records before, at and after a statement. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

extern SdsSourceBindingCandidate *__cdecl get_life_info(_DWORD *life_info, int **event_list,
    unsigned int bitmap_position, SdsSourceScopeOwnerCandidate *owner, int *start_event) __asm__("FUN_004528df");
SdsSourceBindingCandidate *__cdecl slide_life_window(SdsLifeWindow *window, int **event_list,
    unsigned int bitmap_position, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452810");

SdsSourceBindingCandidate *__cdecl slide_life_window(SdsLifeWindow *window, int **event_list,
    unsigned int bitmap_position, SdsSourceScopeOwnerCandidate *owner)
{
    if (bitmap_position)
    {
        if (window->current.event_index == bitmap_position - 1)
            window->previous = window->current;
        else
            get_life_info((_DWORD *)&window->previous, event_list, bitmap_position - 1, owner, nullptr);
    }
    else
        window->previous.kind = 1;

    if (window->next.event_index == bitmap_position)
        window->current = window->next;
    else
        get_life_info((_DWORD *)&window->current, event_list, bitmap_position, owner, (int *)window->previous.action);

    return get_life_info((_DWORD *)&window->next, event_list, bitmap_position + 1, owner, (int *)window->current.action);
}
