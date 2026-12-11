/* 0048f8b1 double_is_infinite (READ: a target double (high word first) with exponent all ones and mantissa zero) */
#include "ccm1q_raw.h"
BOOL __cdecl double_is_infinite(const unsigned int *words) __asm__("FUN_0048f8b1");

BOOL __cdecl double_is_infinite(const unsigned int *words)
{
  return (words[0] & 0x7FFFFFFF) == 0x7FF00000 && !words[1];
}
