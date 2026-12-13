#include "compiler_abi.h"
unsigned int __cdecl negate_fp(unsigned int *negated, unsigned int *operand);

unsigned int __cdecl negate_fp(unsigned int *negated, unsigned int *operand)
{
  unsigned int result;

  *negated = *operand ^ 0x80000000;
  result = operand[1];
  negated[1] = result;
  return result;
}
