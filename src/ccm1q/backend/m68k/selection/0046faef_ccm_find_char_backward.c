/* 0046faef. Search a right-aligned string through its leading nul. */
#include "ccm1q_raw.h"
char *__cdecl ccm_find_char_backward(char *scan_start, char wanted) __asm__("FUN_0046faef");

char *__cdecl ccm_find_char_backward(char *scan_start, char wanted)
{
  while (*scan_start != wanted)
  {
    if (!*scan_start)
      return nullptr;
    --scan_start;
  }
  return scan_start;
}
