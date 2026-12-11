/* 0046dd83 clear_quad_block (READ: four words 0) */
#include "ccm1q_raw.h"
_DWORD *__cdecl clear_quad_block(_DWORD *words) __asm__("FUN_0046dd83");

_DWORD *__cdecl clear_quad_block(_DWORD *words)
{
  *words = 0;
  words[1] = 0;
  words[2] = 0;
  words[3] = 0;
  return words;
}
