/* Test whether every block in the loop has the requested membership link. */
#include "compiler_abi.h"
#include "flow_lists.h"

extern int __cdecl list_contains(unsigned int *membership, int block_address);
int __cdecl all_members_listed(unsigned int *membership, int loop_address);

int __cdecl all_members_listed(unsigned int *membership, int loop_address)
{
    const SdsLoopRecord *loop = (const SdsLoopRecord *)loop_address;
    if (!list_contains(membership, (int)loop->entry_block))
        return 0;
    for (const SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next)
    {
        for (int index = 0; index < (int)chunk->count; ++index)
        {
            if (!list_contains(membership, (int)chunk->blocks[index]))
                return 0;
        }
    }
    return 1;
}
