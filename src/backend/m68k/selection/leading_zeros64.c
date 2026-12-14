#include "compiler_abi.h"
#include "host_scalar_types.h"

int leading_zeros64(unsigned int high_word, unsigned int low_word)
{
  if ( high_word )
    return leading_zero_count(high_word);
  if ( low_word )
    return leading_zero_count(low_word) + 32;
  return 0;
}
