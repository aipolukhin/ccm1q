#include "compiler_abi.h"
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_kind_at(SdsTypeHeader *type_header, int index);
int __cdecl header_is_byte_pointer(SdsTypeHeader *type_header);

int __cdecl header_is_byte_pointer(SdsTypeHeader *type_header)
{
  return header_is_pointer(type_header)
      && !derivation_kind_at(type_header, 1)
      && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_UNSPECIFIED;
}
