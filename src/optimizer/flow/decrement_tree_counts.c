/* Reduce each nesting depth after removing its enclosing loop. */
#include "compiler_abi.h"
#include "flow_lists.h"

void decrement_tree_counts(SdsLoopRecord *first)
{
    for (SdsLoopRecord *loop = first; loop; loop = loop->next_sibling)
    {
        --loop->depth;
        decrement_tree_counts(loop->first_child);
    }
}
