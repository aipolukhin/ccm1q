/* 00478e1b trailing_zeros (READ: the zero bits below the lowest set one) */
#include "ccm1q_raw.h"
int __cdecl trailing_zeros(unsigned int zero_word) __asm__("FUN_00478e1b");

int __cdecl trailing_zeros(unsigned int zero_word)
{
  int zeros; // [esp+Ch] [ebp-4h]

  zeros = 0;
  while ( zero_word && (zero_word & 1) == 0 )
  {
    ++zeros;
    zero_word >>= 1;
  }
  return zeros;
}
