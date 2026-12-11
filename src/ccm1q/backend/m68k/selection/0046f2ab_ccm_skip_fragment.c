/* 0046f2ab. Seek a dollar marker, consuming its selector if one is requested. */
#include "ccm1q_raw.h"

extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
_BYTE *__cdecl ccm_skip_fragment(_BYTE *text, int selector) __asm__("FUN_0046f2ab");

_BYTE *__cdecl ccm_skip_fragment(_BYTE *text, int selector)
{
  char *cursor = (char *)text;
  char *marker;
  while ((marker = lib_strchr(cursor, '$')))
  {
    if (!selector)
      return (_BYTE *)marker;
    if (marker[1] == selector)
      return (_BYTE *)(marker + 2);
    cursor = marker + 1;
  }
  return (_BYTE *)(cursor + lib_strlen(cursor));
}
