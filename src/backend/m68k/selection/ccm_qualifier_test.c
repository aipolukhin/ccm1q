#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);

int __cdecl ccm_qualifier_test(
        SdsTypeHeader *type_header,
        unsigned int qualifier_mask,
        unsigned int derived_kind_mask)
{
  SdsTypeHeader destination;
  int derivation_kind;

  derivation_kind = ccm_derivation_kind(type_header);
  if ( !derivation_kind )
    return (type_header->kind_qualifiers & qualifier_mask) != 0;
  if ( derivation_kind == 2 )
    return 0;
  if ( derivation_kind != 3 )
    return (derivation_kind & derived_kind_mask) != 0;
  ccm_header_base_step(type_header, &destination);
  return ccm_qualifier_test(&destination, qualifier_mask, derived_kind_mask);
}
