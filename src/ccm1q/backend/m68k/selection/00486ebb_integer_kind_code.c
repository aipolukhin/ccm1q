/* 00486ebb integer_kind_code (READ: an integer type's kind code with its unsigned bit; an enumeration (kind 9) by enum_kind_code, a bit field (0xB) by bit_field_kind_code; 0 for a non-integer) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486ebb");

int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header)
{
  int result; // eax

  if ( !ccm_header_is_integer(type_header) )
    return 0;
  if ( (type_header->kind_qualifiers & 0xF) == 9 )
    return enum_kind_code(type_header);
  if ( (type_header->kind_qualifiers & 0xF) != 0xB )
    return type_header->kind_qualifiers & 0x2F;
  LOBYTE(result) = bit_field_kind_code(type_header);
  return result;
}
