/* Return an existing owner ordinal or append the owner to the ordinal table. Return -1
 * at the limit. */
#include "compiler_abi.h"
#include "flow_lists.h"

extern int owner_ordinal_count;
extern int owner_ordinal_limit;
extern SdsSourceScopeOwner *scope_owner_list;
unsigned int assign_owner_ordinal(SdsSourceScopeOwner *owner)
{
  if ( owner->ordinal != -1 )
    return owner->ordinal;
  if ( owner_ordinal_count + 1 >= (unsigned int)owner_ordinal_limit )
    return -1;
  append_index_entry(&object_handle_chunks, owner);
  owner->next_in_source_owner_list = scope_owner_list;
  scope_owner_list = owner;
  return owner_ordinal_count++;
}
