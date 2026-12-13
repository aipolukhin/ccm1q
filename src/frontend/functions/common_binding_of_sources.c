#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);
SdsSourceBinding *__cdecl common_binding_of_sources(int statement, int use, SdsSourceScopeOwner *owner);

SdsSourceBinding *__cdecl common_binding_of_sources(int statement, int use, SdsSourceScopeOwner *owner)
{
  int *source_statement;
  SdsSourceBinding *source_binding;
  int source_index;
  SdsSourceBinding *common_binding;
  int **source_chunk;
  char first_source_pending;

  if ( *(unsigned int *)(use + 8) )
    return find_binding_at(owner, *(unsigned int *)(*(unsigned int *)(use + 8) + 24), 1);
  first_source_pending = 1;
  common_binding = 0;
  for ( source_chunk = *(int ***)(statement + 96); source_chunk; source_chunk = (int **)*source_chunk )
  {
    for ( source_index = 0; *((unsigned short *)source_chunk + 2) > source_index; ++source_index )
    {
      source_statement = source_chunk[source_index + 2];
      source_binding = find_binding_at(owner, *(unsigned int *)(source_statement[7] + 24), 1);
      if ( source_binding || (int *)statement != source_statement )
      {
        if ( first_source_pending )
        {
          common_binding = source_binding;
          first_source_pending = 0;
        }
        else if ( !common_binding || !source_binding || common_binding->location_value != source_binding->location_value || common_binding->location_class != source_binding->location_class )
        {
          return 0;
        }
      }
    }
  }
  return common_binding;
}
