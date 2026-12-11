/* 00483cf4. Remove cached expressions that use or depend on invalidated registers. */
#include "ccm1q_raw.h"

extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int __cdecl reuse_list_remove(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_0048389c");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask) __asm__("FUN_00483cf4");

void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask)
{
    SdsReuseEntryCandidate *successor;
    for (SdsReuseEntryCandidate *entry = reuse_entries; entry; entry = successor)
    {
        /* Removing the entry reuses its next link for the free list. */
        successor = entry->next;
        if ((entry->dependency_mask & invalidated_mask)
            || (register_masks[entry->register_id] & invalidated_mask))
            reuse_list_remove(&reuse_entries, entry);
    }
}
