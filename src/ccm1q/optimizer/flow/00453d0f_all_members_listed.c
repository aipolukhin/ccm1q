/* 00453d0f. Test whether every block in the loop has the requested membership link. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

extern int __cdecl list_contains(_DWORD *membership, int block_address) __asm__("FUN_00453dc3");
int __cdecl all_members_listed(_DWORD *membership, int loop_address) __asm__("FUN_00453d0f");

int __cdecl all_members_listed(_DWORD *membership, int loop_address)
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
