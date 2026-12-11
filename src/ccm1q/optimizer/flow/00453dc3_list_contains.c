/* 00453dc3. Test for a particular link in a block's loop memberships. */
#include "ccm1q_raw.h"
#include "flow_lists.h"

int __cdecl list_contains(_DWORD *membership, int block_address) __asm__("FUN_00453dc3");

int __cdecl list_contains(_DWORD *membership, int block_address)
{
    const SdsSourceFlowBlockCandidate *block = (const SdsSourceFlowBlockCandidate *)block_address;
    const SdsLoopMembership *link = block_loop_membership_head(block);
    for (; link; link = link->next)
    {
        if (link == (const SdsLoopMembership *)membership)
            return 1;
    }
    return 0;
}
