#include "compiler_abi.h"
int __cdecl derivation_entry_count(SdsTypeHeader *type_header);

int __cdecl derivation_entry_count(SdsTypeHeader *type_header)
{
  int is_aggregate;
  int derivation_count;

  derivation_count = type_header->derivation_count;
  if ( type_header->derivation_count && type_header->derivation_index < 0 )
    --derivation_count;
  is_aggregate = (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC;
  return is_aggregate + derivation_count;
}
