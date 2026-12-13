#include "compiler_abi.h"
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
int __cdecl integer_kind_code(SdsTypeHeader *type_header);

int __cdecl integer_kind_code(SdsTypeHeader *type_header)
{
  int result;

  if ( !ccm_header_is_integer(type_header) )
    return 0;
  if ( (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
    return enum_kind_code(type_header);
  if ( (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_BIT_FIELD )
    return type_header->kind_qualifiers & 0x2F;
  CCM1Q_LOW_U8(result) = bit_field_kind_code(type_header);
  return result;
}
