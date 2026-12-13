#include "compiler_abi.h"
extern unsigned int leading_zeros64(unsigned int, int);
extern int sds_shift_left(int, int *, int, int);
int normalize64(int high_part, int *low_part)
{
  int zeros;

  if ( *(char *)(high_part + 3) < 0 || !*(unsigned int *)high_part && !*low_part )
    return 0;
  zeros = leading_zeros64(*(unsigned int *)high_part, *low_part);
  sds_shift_left(high_part, low_part, zeros, 0);
  return zeros;
}
