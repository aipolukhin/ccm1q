/* Remove cached expressions that use or depend on invalidated registers. */
#include "compiler_abi.h"

extern SdsReuseEntry *reuse_entries;
extern int __cdecl reuse_list_remove(SdsReuseEntry **head, SdsReuseEntry *entry);
extern unsigned int register_masks[24];
void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask);

void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask)
{
    SdsReuseEntry *successor;
    for (SdsReuseEntry *entry = reuse_entries; entry; entry = successor)
    {
        /* Removing the entry reuses its next link for the free list. */
        successor = entry->next;
        if ((entry->dependency_mask & invalidated_mask)
            || (register_masks[entry->register_id] & invalidated_mask))
            reuse_list_remove(&reuse_entries, entry);
    }
}
