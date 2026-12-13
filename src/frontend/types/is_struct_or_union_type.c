#include "compiler_abi.h"
int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);

int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type)
{
  int result;
  int base_kind;

  result = false;
  if ( !source_type->derivation_count )
  {
    base_kind = source_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
    if ( base_kind == 10 || base_kind == 12 )
      return true;
  }
  return result;
}
