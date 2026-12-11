/* 00457d28 clear_quad (READ: four words 0) */
#include "ccm1q_raw.h"
_DWORD *__cdecl clear_quad(_DWORD *words) __asm__("FUN_00457d28");

_DWORD *__cdecl clear_quad(_DWORD *words)
{
  *words = 0;
  words[1] = 0;
  words[2] = 0;
  words[3] = 0;
  return words;
}
