/* 00487e73 argument_promotion_code (READ: the promotion code of an argument for a formal (0040bcb5)) */
#include "ccm1q_raw.h"
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
int __cdecl argument_promotion_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487e73");

int __cdecl argument_promotion_code(SdsTypeHeaderCandidate *type_header)
{
  int arithmetic_kind; // [esp+Ch] [ebp-4h]

  arithmetic_kind = arithmetic_conversion_code(type_header, type_header);
  if ( arithmetic_kind == 6 )
    return 7;
  return arithmetic_kind;
}
