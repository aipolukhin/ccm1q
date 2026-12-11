/* 0049670d leading_zeros64 (READ: the leading zeros of (high, low) (0 for 0)) */
#include "ccm1q_raw.h"
extern int __cdecl leading_zero_count(int a1) __asm__("FUN_004966a0");
int __cdecl leading_zeros64(int high_word, int low_word) __asm__("FUN_0049670d");

int __cdecl leading_zeros64(int high_word, int low_word)
{
  if ( high_word )
    return leading_zero_count(high_word);
  if ( low_word )
    return leading_zero_count(low_word) + 32;
  return 0;
}
