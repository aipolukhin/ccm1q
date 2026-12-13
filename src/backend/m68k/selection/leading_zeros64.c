#include "compiler_abi.h"
extern int __cdecl leading_zero_count(int);
int __cdecl leading_zeros64(int high_word, int low_word);

int __cdecl leading_zeros64(int high_word, int low_word)
{
  if ( high_word )
    return leading_zero_count(high_word);
  if ( low_word )
    return leading_zero_count(low_word) + 32;
  return 0;
}
