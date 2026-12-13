/* Decrement the pending count at each node in the loop tree. */
#include "compiler_abi.h"
#include "flow_lists.h"

void __cdecl decrement_tree_counts(unsigned int *loop_words);

void __cdecl decrement_tree_counts(unsigned int *loop_words)
{
    for (SdsLoopRecord *loop = (SdsLoopRecord *)loop_words; loop; loop = loop->next_sibling)
    {
        --loop->pending_count;
        decrement_tree_counts((unsigned int *)loop->first_child);
    }
}
