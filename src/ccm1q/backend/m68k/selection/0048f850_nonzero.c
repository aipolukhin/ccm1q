/* 0048f850. Test the magnitude words of an encoded floating value, treating both signs of zero
 * alike. */
#include "ccm1q_raw.h"
BOOL __cdecl nonzero(_DWORD *words) __asm__("FUN_0048f850");

BOOL __cdecl nonzero(_DWORD *words)
{
  return (*words & 0x7FFFFFFF) != 0 || words[1];
}
