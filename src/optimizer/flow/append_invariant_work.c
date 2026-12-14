/* Append an entry to the loop pass's doubly linked list. */
#include "compiler_abi.h"
#include "flow_lists.h"

void append_invariant_work(SdsInvariantQueue *list, SdsInvariantWorkItem *entry)
{
    entry->next = 0;
    entry->previous = list->tail;
    if (list->tail)
        list->tail->next = entry;
    else
        list->head = entry;
    list->tail = entry;
}
