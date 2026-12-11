/* 004540d4. Decrement the pending count at each node in the loop tree. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

void __cdecl decrement_tree_counts(_DWORD *loop_words) __asm__("FUN_004540d4");

void __cdecl decrement_tree_counts(_DWORD *loop_words)
{
    for (SdsLoopRecord *loop = (SdsLoopRecord *)loop_words; loop; loop = loop->next_sibling)
    {
        --loop->pending_count;
        decrement_tree_counts((_DWORD *)loop->first_child);
    }
}
