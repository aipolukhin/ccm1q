/* 00455e5a. Append an entry to the loop pass's doubly linked list. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

int __cdecl append_block_list(_DWORD *list_words, int entry_address) __asm__("FUN_00455e5a");

int __cdecl append_block_list(_DWORD *list_words, int entry_address)
{
    SdsFlowList *list = (SdsFlowList *)list_words;
    SdsFlowListEntry *entry = (SdsFlowListEntry *)entry_address;
    entry->next = nullptr;
    entry->previous = list->tail;
    if (list->tail)
        list->tail->next = entry;
    else
        list->head = entry;
    list->tail = entry;
    return entry_address;
}
