#include "compiler_abi.h"
extern int __cdecl arithmetic_conversion_code(SdsTypeHeader *first_type, SdsTypeHeader *second_type);
int __cdecl argument_promotion_code(SdsTypeHeader *type_header);

int __cdecl argument_promotion_code(SdsTypeHeader *type_header)
{
  int arithmetic_kind;

  arithmetic_kind = arithmetic_conversion_code(type_header, type_header);
  if ( arithmetic_kind == 6 )
    return 7;
  return arithmetic_kind;
}
