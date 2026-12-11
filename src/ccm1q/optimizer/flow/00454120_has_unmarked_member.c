/* 00454120. Test whether any member of the loop lacks the 0x400 mark. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

int __cdecl has_unmarked_member(int loop_address) __asm__("FUN_00454120");

int __cdecl has_unmarked_member(int loop_address)
{
    const SdsLoopRecord *loop = (const SdsLoopRecord *)loop_address;
    for (const SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next)
    {
        for (int index = 0; index < (int)chunk->count; ++index)
        {
            if (!(chunk->blocks[index]->flags_04 & 0x400))
                return 1;
        }
    }
    return 0;
}
