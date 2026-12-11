/* 00485be3 header_is_byte_pointer (READ: a pointer to kind 0 (0048572d(type, 1) zero): construct_72 / make_assignment retype it to the other operand's type) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
BOOL __cdecl header_is_byte_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485be3");

BOOL __cdecl header_is_byte_pointer(SdsTypeHeaderCandidate *type_header)
{
  return header_is_pointer(type_header)
      && !derivation_kind_at(type_header, 1)
      && (type_header->kind_qualifiers & 0xF) == 0;
}
