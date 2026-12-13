#include "compiler_abi.h"
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
int __cdecl class_object_or_reference(SdsTypeHeader *type_header, int allow_reference);

int __cdecl class_object_or_reference(SdsTypeHeader *type_header, int allow_reference)
{
  return derivation_has_kind16(type_header)
      || (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_STRUCT
      && (type_header->derivation_count == 1 && (ccm_derivation_kind(type_header) & 4) != 0
       || allow_reference && type_header->derivation_count == 1 && (ccm_derivation_kind(type_header) & 8) != 0
       || !allow_reference && !type_header->derivation_count);
}
