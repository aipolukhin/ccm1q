/* Test whether every block in the loop has the requested membership link. */
#include "compiler_abi.h"
#include "flow_lists.h"

int all_members_listed(const SdsLoopRecord *outer, const SdsLoopRecord *inner)
{
    if (!list_contains(outer, inner->entry_block))
        return 0;
    for (const SdsLoopMembers *chunk = inner->members; chunk; chunk = chunk->next)
    {
        for (int index = 0; index < (int)chunk->count; ++index)
        {
            if (!list_contains(outer, chunk->blocks[index]))
                return 0;
        }
    }
    return 1;
}
