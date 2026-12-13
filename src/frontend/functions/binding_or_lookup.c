/* Use an existing binding, or find one at the block's first statement. */
#include "compiler_abi.h"
#include "flow_lists.h"

SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);

SdsSourceBinding *binding_or_lookup(const SdsSourceFlowBlock *block, SdsSourceScopeOwner *owner,
                                    SdsSourceBinding *existing)
{
  if (!existing && block)
    return find_binding_at(owner, block->first_statement->statement_index, 1);
  return existing;
}
