#include "compiler_abi.h"

int sds_shift_left(int high_word, int *low_part, int shift_count, int fill)
{
  unsigned int *high = (unsigned int *)high_word;
  int sign_bit = (*high & (1u << 31)) != 0;
  if (shift_count >= 32) {
    *high = *low_part;
    *low_part = 0;
    shift_count -= 32;
  }
  if (shift_count >= 32) {
    *high = 0;
  } else if (shift_count > 0) {
    *high = ((unsigned int)*low_part >> (32 - shift_count)) | (*high << shift_count);
    *low_part = (unsigned int)fill | ((unsigned int)*low_part << shift_count);
  }
  return sign_bit;
}
