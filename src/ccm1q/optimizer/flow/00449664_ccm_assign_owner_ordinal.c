/* 00449664. Return an existing owner ordinal or append the owner to the ordinal table. Return -1
 * at the limit. */
#include "ccm1q_raw.h"
extern int owner_ordinal_count __asm__("DAT_004bd660");
extern int owner_ordinal_limit __asm__("DAT_004b8600");
extern int __cdecl append_index_entry(_DWORD *, int) __asm__("FUN_00449413");
extern _DWORD owner_ordinal_table[2] __asm__("DAT_004b8618");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
int __cdecl ccm_assign_owner_ordinal(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00449664");

int __cdecl ccm_assign_owner_ordinal(SdsSourceScopeOwnerCandidate *owner)
{
  if ( owner->opaque_ordinal_1c != -1 )
    return owner->opaque_ordinal_1c;
  if ( owner_ordinal_count + 1 >= (unsigned int)owner_ordinal_limit )
    return -1;
  append_index_entry(owner_ordinal_table, (int)owner);
  owner->next_in_source_owner_list_00 = scope_owner_list;
  scope_owner_list = owner;
  return owner_ordinal_count++;
}
