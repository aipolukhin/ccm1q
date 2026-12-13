#include "compiler_abi.h"
extern int leading_zero_count(int);
int leading_zeros64(int high_word, int low_word)
{
  if ( high_word )
    return leading_zero_count(high_word);
  if ( low_word )
    return leading_zero_count(low_word) + 32;
  return 0;
}
