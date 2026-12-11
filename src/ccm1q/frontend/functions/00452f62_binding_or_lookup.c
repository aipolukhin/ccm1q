/* 00452f62. Use the existing binding, or find one at the block's first statement. */
#include "ccm1q_raw.h"

extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner,
    unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");
SdsSourceBindingCandidate *__cdecl binding_or_lookup(int block_address,
    SdsSourceScopeOwnerCandidate *owner, int existing_binding) __asm__("FUN_00452f62");

SdsSourceBindingCandidate *__cdecl binding_or_lookup(int block_address,
    SdsSourceScopeOwnerCandidate *owner, int existing_binding)
{
    if (!existing_binding && block_address)
    {
        const SdsSourceFlowBlockCandidate *block = (const SdsSourceFlowBlockCandidate *)block_address;
        return find_binding_at(owner, block->statement_head_18->statement_index_18, 1);
    }
    return (SdsSourceBindingCandidate *)existing_binding;
}
