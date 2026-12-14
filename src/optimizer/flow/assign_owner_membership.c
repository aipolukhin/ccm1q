/* Return an existing membership index or append the owner to the membership table. */
#include "compiler_abi.h"
#include "flow_lists.h"

int ccm_template_error(char *Source);
extern char str_too_many_variables[];
extern unsigned int membership_count;
unsigned int assign_owner_membership(SdsSourceScopeOwner *owner)
{
  if ( owner->membership_index != -1 )
    return owner->membership_index;
  if ( membership_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_variables);
  append_index_entry(&variable_handle_chunks, owner);
  return membership_count++;
}
