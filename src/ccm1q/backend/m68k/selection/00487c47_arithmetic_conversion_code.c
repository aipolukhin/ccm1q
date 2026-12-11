/* 00487c47 arithmetic_conversion_code (READ: both arithmetic: long double 8, double 7, float 6, else the promoted integer codes (unsigned long 37 wins)) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_arithmetic(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485b6f");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int __cdecl integer_promotion_code(SdsTypeHeaderCandidate *type_header, int first_base_kind) __asm__("FUN_00487d9a");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern __int16 long_type_width __asm__("DAT_004bdb8a");
int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");

int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type)
{
  int second_base_kind; // [esp+Ch] [ebp-8h]
  int second_promoted_kind; // [esp+Ch] [ebp-8h]
  int first_base_kind; // [esp+10h] [ebp-4h]
  int first_promoted_kind; // [esp+10h] [ebp-4h]

  if ( !header_is_arithmetic(first_type) || !header_is_arithmetic(second_type) )
    return 0;
  first_base_kind = type_base_code(first_type);
  second_base_kind = type_base_code(second_type);
  if ( first_base_kind == 8 || second_base_kind == 8 )
    return 8;
  if ( first_base_kind == 7 || second_base_kind == 7 )
    return 7;
  if ( first_base_kind == 6 || second_base_kind == 6 )
    return 6;
  first_promoted_kind = integer_promotion_code(first_type, first_base_kind);
  second_promoted_kind = integer_promotion_code(second_type, second_base_kind);
  if ( second_promoted_kind == first_promoted_kind || second_promoted_kind == 4 )
    return first_promoted_kind;
  if ( first_promoted_kind == 4 )
    return second_promoted_kind;
  if ( first_promoted_kind == 37 || second_promoted_kind == 37 )
    return 37;
  if ( int_type_width == long_type_width )
    return 37;
  return 5;
}
