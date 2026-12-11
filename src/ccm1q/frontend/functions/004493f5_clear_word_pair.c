/* 004493f5 clear_word_pair (READ: the two words cleared, the value the pointer) */
#include "ccm1q_raw.h"
_DWORD *__cdecl clear_word_pair(_DWORD *words) __asm__("FUN_004493f5");

_DWORD *__cdecl clear_word_pair(_DWORD *words)
{
  *words = 0;
  words[1] = 0;
  return words;
}
