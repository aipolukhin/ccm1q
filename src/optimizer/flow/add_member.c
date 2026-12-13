/* Append a block and its flags to the first loop-member chunk with room. */
#include "compiler_abi.h"
#include "flow_lists.h"

SdsLoopMembers *allocate_loop_members_chunk(void);
void add_member(SdsLoopRecord *loop, SdsSourceFlowBlock *block, unsigned char member_flags)
{
    SdsLoopMembers **link = &loop->members;
    while (*link && (*link)->count >= SDS_LOOP_MEMBERS_PER_CHUNK)
        link = &(*link)->next;

    SdsLoopMembers *chunk = *link;
    if (!chunk)
    {
        chunk = allocate_loop_members_chunk();
        chunk->next = 0;
        chunk->count = 0;
        *link = chunk;
    }

    chunk->blocks[chunk->count] = block;
    chunk->flags[chunk->count++] = member_flags;
}
