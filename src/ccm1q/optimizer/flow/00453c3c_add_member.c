/* 00453c3c. Append a block and its flags to the first loop-member chunk with room. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

extern _DWORD *__cdecl allocate_block128_48(_DWORD *allocation_out) __asm__("FUN_00429e64");
_DWORD *__cdecl add_member(int loop_address, int block_address, char member_flags) __asm__("FUN_00453c3c");

_DWORD *__cdecl add_member(int loop_address, int block_address, char member_flags)
{
    SdsLoopRecord *loop = (SdsLoopRecord *)loop_address;
    SdsLoopMembers **link = &loop->members;
    while (*link && (*link)->count >= SDS_LOOP_MEMBERS_PER_CHUNK)
        link = &(*link)->next;

    SdsLoopMembers *chunk = *link;
    if (!chunk)
    {
        _DWORD allocation;
        allocate_block128_48(&allocation);
        chunk = (SdsLoopMembers *)allocation;
        chunk->next = nullptr;
        chunk->count = 0;
        *link = chunk;
    }

    chunk->blocks[chunk->count] = (SdsSourceFlowBlockCandidate *)block_address;
    chunk->flags[chunk->count++] = member_flags;
    return (_DWORD *)chunk;
}
