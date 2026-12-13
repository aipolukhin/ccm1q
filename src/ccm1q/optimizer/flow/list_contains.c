/* Test for a particular link in a block's loop memberships. */
#include "compiler_abi.h"
#include "flow_lists.h"

int __cdecl list_contains(unsigned int *membership, int block_address);

int __cdecl list_contains(unsigned int *membership, int block_address)
{
    const SdsSourceFlowBlock *block = (const SdsSourceFlowBlock *)block_address;
    const SdsLoopMembership *link = block_loop_membership_head(block);
    for (; link; link = link->next)
    {
        if (link == (const SdsLoopMembership *)membership)
            return 1;
    }
    return 0;
}
