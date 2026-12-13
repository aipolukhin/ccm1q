#include "compiler_abi.h"

unsigned int leading_zeros64(unsigned int, int);
int sds_shift_left(int, int *, int, int);

int normalize64(int high_part, int *low_part)
{
  unsigned int high = *(const unsigned int *)high_part;
  if ((high & (1u << 31)) || (!high && !*low_part))
    return 0;
  int zeros = leading_zeros64(high, *low_part);
  sds_shift_left(high_part, low_part, zeros, 0);
  return zeros;
}
