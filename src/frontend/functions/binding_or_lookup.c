/* Use the existing binding, or find one at the block's first statement. */
#include "compiler_abi.h"

extern SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner,
    unsigned int bitmap_position, int list_selector);
SdsSourceBinding *binding_or_lookup(int block_address,
    SdsSourceScopeOwner *owner, int existing_binding);

SdsSourceBinding *binding_or_lookup(int block_address,
    SdsSourceScopeOwner *owner, int existing_binding)
{
    if (!existing_binding && block_address)
    {
        const SdsSourceFlowBlock *block = (const SdsSourceFlowBlock *)block_address;
        return find_binding_at(owner, block->first_statement->statement_index, 1);
    }
    return (SdsSourceBinding *)existing_binding;
}
