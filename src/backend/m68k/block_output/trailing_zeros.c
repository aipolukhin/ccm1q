#include "compiler_abi.h"

int trailing_zeros(unsigned int zero_word)
{
  int zeros;

  zeros = 0;
  while ( zero_word && (zero_word & 1) == 0 )
  {
    ++zeros;
    zero_word >>= 1;
  }
  return zeros;
}
