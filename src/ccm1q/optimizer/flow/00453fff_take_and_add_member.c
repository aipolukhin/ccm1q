/* 00453fff. Remove the matching head membership and add an unmarked block to a loop. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

extern int __cdecl add_member_marked(int loop_address, int block_address, char member_flags) __asm__("FUN_00453c13");
int __cdecl take_and_add_member(int loop_address, int block_address, char member_flags,
                               _DWORD *head_membership) __asm__("FUN_00453fff");

int __cdecl take_and_add_member(int loop_address, int block_address, char member_flags, _DWORD *head_membership)
{
    SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
    const SdsLoopMembership *membership = (const SdsLoopMembership *)head_membership;
    if (block_loop_membership_head(block) == membership)
        set_block_loop_membership_head(block, membership->next);
    if (!(block->flags_04 & 0x400))
        return add_member_marked(loop_address, block_address, member_flags);
    return block_address;
}
