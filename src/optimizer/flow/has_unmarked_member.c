/* Test whether any member of the loop is outside the current marked set. */
#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

int has_unmarked_member(const SdsLoopRecord *loop)
{
    for (const SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next)
    {
        for (int index = 0; index < (int)chunk->count; ++index)
        {
            if (!(chunk->blocks[index]->flags & SDS_BLOCK_MARKED_LOOP_MEMBER))
                return 1;
        }
    }
    return 0;
}
