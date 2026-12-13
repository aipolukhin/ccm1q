#include "compiler_abi.h"
extern int __cdecl header_is_arithmetic(SdsTypeHeader *type_header);
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl integer_promotion_code(SdsTypeHeader *type_header, int first_base_kind);
extern short int_type_width;
extern short long_type_width;
int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);

int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type)
{
  int second_base_kind;
  int second_promoted_kind;
  int first_base_kind;
  int first_promoted_kind;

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
