#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int depth);

int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int depth)
{
  SdsDerivationEntry *derivation_table;

  if ( type_header->derivation_count <= depth )
    return 0;
  if ( !depth )
    return ccm_derivation_kind(type_header);
  derivation_table = type_header->derivation_table;
  if ( type_header->derivation_index >= 0 )
    return derivation_table[depth + type_header->derivation_index].kind_or_flags;
  else
    return derivation_table[depth - 1].kind_or_flags;
}
