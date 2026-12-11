/* 0048f8ef double_is_denormal (READ: a target double (high word first) with exponent zero and mantissa not zero) */
#include "ccm1q_raw.h"
BOOL __cdecl double_is_denormal(const unsigned int *words) __asm__("FUN_0048f8ef");

BOOL __cdecl double_is_denormal(const unsigned int *words)
{
  return (words[0] & 0x7FF00000) == 0 && ((words[0] & 0xFFFFF) != 0 || words[1]);
}
