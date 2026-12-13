/* Remove the matching head membership and add an unmarked block to a loop. */
#include "compiler_abi.h"
#include "flow_lists.h"

extern int __cdecl add_member_marked(int loop_address, int block_address, char member_flags);
int __cdecl take_and_add_member(int loop_address, int block_address, char member_flags,
                               unsigned int *head_membership);

int __cdecl take_and_add_member(int loop_address, int block_address, char member_flags, unsigned int *head_membership)
{
    SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
    const SdsLoopMembership *membership = (const SdsLoopMembership *)head_membership;
    if (block_loop_membership_head(block) == membership)
        set_block_loop_membership_head(block, membership->next);
    if (!(block->flags & 0x400))
        return add_member_marked(loop_address, block_address, member_flags);
    return block_address;
}
