/* Test whether any member of the loop lacks the 0x400 mark. */
#include "compiler_abi.h"
#include "flow_lists.h"

int __cdecl has_unmarked_member(int loop_address);

int __cdecl has_unmarked_member(int loop_address)
{
    const SdsLoopRecord *loop = (const SdsLoopRecord *)loop_address;
    for (const SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next)
    {
        for (int index = 0; index < (int)chunk->count; ++index)
        {
            if (!(chunk->blocks[index]->flags & 0x400))
                return 1;
        }
    }
    return 0;
}
