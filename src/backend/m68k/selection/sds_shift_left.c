#include "compiler_abi.h"
int __cdecl sds_shift_left(int high_word, int *low_part, int shift_count, int fill);

int __cdecl sds_shift_left(int high_word, int *low_part, int shift_count, int fill)
{
  int sign_bit;

  sign_bit = *(char *)(high_word + 3) < 0;
  if ( shift_count >= 32 )
  {
    *(unsigned int *)high_word = *low_part;
    *low_part = 0;
    shift_count -= 32;
  }
  if ( shift_count < 32 )
  {
    if ( shift_count > 0 )
    {
      *(unsigned int *)high_word = ((unsigned int)*low_part >> (32 - shift_count)) | (*(unsigned int *)high_word << shift_count);
      *low_part = fill | (*low_part << shift_count);
    }
  }
  else
  {
    *(unsigned int *)high_word = 0;
  }
  return sign_bit;
}
