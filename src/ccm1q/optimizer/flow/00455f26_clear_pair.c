/* 00455f26 clear_pair (READ: two words 0) */
#include "ccm1q_raw.h"
_DWORD *__cdecl clear_pair(_DWORD *word_pair) __asm__("FUN_00455f26");

_DWORD *__cdecl clear_pair(_DWORD *word_pair)
{
  *word_pair = 0;
  word_pair[1] = 0;
  return word_pair;
}
