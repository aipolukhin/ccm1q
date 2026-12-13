/* Search a right-aligned string through its leading nul. */
#include "compiler_abi.h"
char *__cdecl ccm_find_char_backward(char *scan_start, char wanted);

char *__cdecl ccm_find_char_backward(char *scan_start, char wanted)
{
  while (*scan_start != wanted)
  {
    if (!*scan_start)
      return 0;
    --scan_start;
  }
  return scan_start;
}
