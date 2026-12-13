/* Return an existing membership index or append the owner to the membership table. */
#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_too_many_variables[];
extern unsigned int membership_count;
extern int __cdecl append_index_entry(unsigned int *, int);
extern unsigned int ccm1q_ref_variable_handle_chunks[2];
unsigned int __cdecl ccm_assign_owner_membership(SdsSourceScopeOwner *owner);

unsigned int __cdecl ccm_assign_owner_membership(SdsSourceScopeOwner *owner)
{
  if ( owner->membership_index != -1 )
    return owner->membership_index;
  if ( membership_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_variables);
  append_index_entry(ccm1q_ref_variable_handle_chunks, (int)owner);
  return membership_count++;
}
