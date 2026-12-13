/* Return an existing owner ordinal or append the owner to the ordinal table. Return -1
 * at the limit. */
#include "compiler_abi.h"
extern int owner_ordinal_count;
extern int owner_ordinal_limit;
extern int __cdecl append_index_entry(unsigned int *, int);
extern unsigned int owner_ordinal_table[2];
extern SdsSourceScopeOwner *scope_owner_list;
int __cdecl ccm_assign_owner_ordinal(SdsSourceScopeOwner *owner);

int __cdecl ccm_assign_owner_ordinal(SdsSourceScopeOwner *owner)
{
  if ( owner->ordinal != -1 )
    return owner->ordinal;
  if ( owner_ordinal_count + 1 >= (unsigned int)owner_ordinal_limit )
    return -1;
  append_index_entry(owner_ordinal_table, (int)owner);
  owner->next_in_source_owner_list = scope_owner_list;
  scope_owner_list = owner;
  return owner_ordinal_count++;
}
