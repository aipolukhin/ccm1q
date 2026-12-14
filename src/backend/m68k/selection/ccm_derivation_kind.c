/* Read the current derivation kind or decode an inline negative derivation index. */
#include "type_queries.h"

int ccm_derivation_kind(const void *record)
{
  const SdsTypeHeader *type_header = record;

  if ( !type_header->derivation_count )
    return 0;
  if ( type_header->derivation_index >= 0 )
    return type_header->derivation_table[type_header->derivation_index].kind_or_flags;
  return -type_header->derivation_index;
}
