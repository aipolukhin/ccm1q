/* 00455eb3. Unlink a loop-list entry and return its predecessor. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

int __cdecl unlink_block_list(_DWORD *list_words, int entry_address) __asm__("FUN_00455eb3");

int __cdecl unlink_block_list(_DWORD *list_words, int entry_address)
{
    SdsFlowList *list = (SdsFlowList *)list_words;
    SdsFlowListEntry *entry = (SdsFlowListEntry *)entry_address;
    if (entry->previous)
        entry->previous->next = entry->next;
    else
        list->head = entry->next;
    SdsFlowListEntry *previous = entry->previous;
    if (entry->next)
        entry->next->previous = previous;
    else
        list->tail = previous;
    return (int)previous;
}
