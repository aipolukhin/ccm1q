#include "compiler_abi.h"
extern int __cdecl header_is_bit_field(unsigned char *);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl always_true(SdsTypeHeader *ignored_type_header);
int __cdecl types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);

int __cdecl types_compatible(SdsTypeHeader *first, SdsTypeHeader *second)
{
  int second_class;
  int second_size;
  SdsTypeHeader first_integer_type;

  if ( header_is_bit_field(second) )
    return 0;
  if ( header_is_bit_field(first) )
  {
    first_integer_type = (SdsTypeHeader){.kind_qualifiers = bit_field_kind_code(first)};
    first = &first_integer_type;
  }
  second_class = backend_type_class(second);
  if ( second_class == backend_type_class(first) )
    return 1;
  second_size = sizeof_units(second);
  if ( second_size != sizeof_units(first) )
    return 0;
  return ccm_header_is_integer(first) && ccm_header_is_integer(second)
      || ccm_header_is_integer(first) && (header_is_pointer(second) || derivation_has_kind8(second)) && always_true(second)
      || (header_is_pointer(first) || derivation_has_kind8(first)) && ccm_header_is_integer(second) && always_true(first);
}
