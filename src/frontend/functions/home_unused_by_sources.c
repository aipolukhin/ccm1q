#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);
int __cdecl home_unused_by_sources(int statement, int use, SdsSourceScopeOwner *owner, int home_kind, int home_location);

int __cdecl home_unused_by_sources(int statement, int use, SdsSourceScopeOwner *owner, int home_kind, int home_location)
{
  int source_index;
  int **source_chunk;
  SdsSourceBinding *direct_binding;
  SdsSourceBinding *source_binding;
  char location_class;

  if ( home_kind == 1 )
    location_class = 97;
  else
    location_class = 96;
  if ( *(unsigned int *)(use + 8) )
  {
    if ( *(unsigned int *)(use + 24) == 1 )
    {
      return 0;
    }
    else
    {
      direct_binding = find_binding_at(owner, *(unsigned int *)(*(unsigned int *)(use + 8) + 24), 1);
      return !direct_binding || direct_binding->location_value != home_location || (char)direct_binding->location_class != location_class;
    }
  }
  else if ( *(unsigned int *)(statement + 96) )
  {
    for ( source_chunk = *(int ***)(statement + 96); source_chunk; source_chunk = (int **)*source_chunk )
    {
      for ( source_index = 0; *((unsigned short *)source_chunk + 2) > source_index; ++source_index )
      {
        source_binding = find_binding_at(owner, *(unsigned int *)(source_chunk[source_index + 2][7] + 24), 1);
        if ( source_binding && source_binding->location_value == home_location && (char)source_binding->location_class == location_class )
          return 0;
      }
    }
    return 1;
  }
  else
  {
    return 0;
  }
}
