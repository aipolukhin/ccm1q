/* Append an entry to the loop pass's doubly linked list. */
#include "compiler_abi.h"
#include "flow_lists.h"

int __cdecl append_block_list(unsigned int *list_words, int entry_address);

int __cdecl append_block_list(unsigned int *list_words, int entry_address)
{
    SdsFlowList *list = (SdsFlowList *)list_words;
    SdsFlowListEntry *entry = (SdsFlowListEntry *)entry_address;
    entry->next = 0;
    entry->previous = list->tail;
    if (list->tail)
        list->tail->next = entry;
    else
        list->head = entry;
    list->tail = entry;
    return entry_address;
}
