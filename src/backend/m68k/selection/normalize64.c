#include "compiler_abi.h"
#include "float_arithmetic.h"
#include "host_scalar_types.h"


int normalize64(unsigned int *high_part, unsigned int *low_part)
{
  unsigned int high = *high_part;
  if ((high & (1u << 31)) || (!high && !*low_part))
    return 0;
  int zeros = leading_zeros64(high, *low_part);
  sds_shift_left(high_part, low_part, zeros, 0);
  return zeros;
}
