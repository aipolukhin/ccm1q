#include "compiler_abi.h"
#include "float_arithmetic.h"

int sds_shift_left(unsigned int *high, unsigned int *low_part, int shift_count, int fill)
{
  int sign_bit = (*high & (1u << 31)) != 0;
  if (shift_count >= 32) {
    *high = *low_part;
    *low_part = 0;
    shift_count -= 32;
  }
  if (shift_count >= 32) {
    *high = 0;
  } else if (shift_count > 0) {
    *high = (*low_part >> (32 - shift_count)) | (*high << shift_count);
    *low_part = (unsigned int)fill | (*low_part << shift_count);
  }
  return sign_bit;
}
