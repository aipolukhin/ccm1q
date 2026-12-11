/* 0048f954 negate_fp (READ: make_negate: the double in two words with the sign bit flipped) */
#include "ccm1q_raw.h"
unsigned int __cdecl negate_fp(unsigned int *negated, _DWORD *operand) __asm__("FUN_0048f954");

unsigned int __cdecl negate_fp(unsigned int *negated, _DWORD *operand)
{
  unsigned int result; // eax

  *negated = *operand ^ 0x80000000;
  result = operand[1];
  negated[1] = result;
  return result;
}
