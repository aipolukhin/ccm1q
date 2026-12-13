/* Read the current derivation kind or decode an inline negative derivation index. */
#include "compiler_abi.h"
int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);

int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header)
{
  if ( !type_header->derivation_count )
    return 0;
  if ( type_header->derivation_index >= 0 )
    return type_header->derivation_table[type_header->derivation_index].kind_or_flags;
  return -type_header->derivation_index;
}
