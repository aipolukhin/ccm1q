/* 00489a91 types_compatible (READ: type compatibility (decay/convert inverses)) */
#include "ccm1q_raw.h"
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl always_true(SdsTypeHeaderCandidate *ignored_type_header) __asm__("FUN_0041ff37");
int __cdecl types_compatible(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00489a91");

int __cdecl types_compatible(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second)
{
  int second_class; // ebx
  int second_size; // ebx
  SdsTypeHeaderCandidate first_integer_type;

  if ( header_is_bit_field(second) )
    return 0;
  if ( header_is_bit_field(first) )
  {
    first_integer_type = (SdsTypeHeaderCandidate){.kind_qualifiers = bit_field_kind_code(first)};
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
