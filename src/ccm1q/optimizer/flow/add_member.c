/* Append a block and its flags to the first loop-member chunk with room. */
#include "compiler_abi.h"
#include "flow_lists.h"

extern unsigned int *__cdecl allocate_loop_members_chunk(unsigned int *allocation_out);
unsigned int *__cdecl add_member(int loop_address, int block_address, char member_flags);

unsigned int *__cdecl add_member(int loop_address, int block_address, char member_flags)
{
    SdsLoopRecord *loop = (SdsLoopRecord *)loop_address;
    SdsLoopMembers **link = &loop->members;
    while (*link && (*link)->count >= SDS_LOOP_MEMBERS_PER_CHUNK)
        link = &(*link)->next;

    SdsLoopMembers *chunk = *link;
    if (!chunk)
    {
        unsigned int allocation;
        allocate_loop_members_chunk(&allocation);
        chunk = (SdsLoopMembers *)allocation;
        chunk->next = 0;
        chunk->count = 0;
        *link = chunk;
    }

    chunk->blocks[chunk->count] = (SdsSourceFlowBlock *)block_address;
    chunk->flags[chunk->count++] = member_flags;
    return (unsigned int *)chunk;
}
