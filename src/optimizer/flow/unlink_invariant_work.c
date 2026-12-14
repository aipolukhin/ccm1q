/* Unlink an entry from the loop pass work queue. */
#include "compiler_abi.h"
#include "flow_lists.h"

void unlink_invariant_work(SdsInvariantQueue *list, SdsInvariantWorkItem *entry)
{
    if (entry->previous)
        entry->previous->next = entry->next;
    else
        list->head = entry->next;
    SdsInvariantWorkItem *previous = entry->previous;
    if (entry->next)
        entry->next->previous = previous;
    else
        list->tail = previous;
}
