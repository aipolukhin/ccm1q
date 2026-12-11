/* 0046f210. Return the bit index, or -1 for an empty word. */
#include "ccm1q_raw.h"
int __cdecl ccm_lowest_set_bit(int bits) __asm__("FUN_0046f210");

int __cdecl ccm_lowest_set_bit(int bits)
{
  return __builtin_ffs(bits) - 1;
}
