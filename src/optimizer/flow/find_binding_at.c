#include "compiler_abi.h"
extern int bv_test(unsigned int *, unsigned int);
SdsSourceBinding *find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);

SdsSourceBinding *find_binding_at(
        SdsSourceScopeOwner *owner,
        unsigned int bitmap_position,
        int list_selector)
{
  struct SdsSourceBinding *first_binding;

  if ( list_selector )
    first_binding = owner->first_binding;
  else
    first_binding = owner->second_binding;
  if ( bitmap_position != -1 )
  {
    while ( first_binding )
    {
      if ( !first_binding->statement_index_bitmap
        || bv_test(&first_binding->statement_index_bitmap->next, bitmap_position) )
      {
        break;
      }
      first_binding = first_binding->next_in_owner_list_candidate;
    }
  }
  return first_binding;
}
