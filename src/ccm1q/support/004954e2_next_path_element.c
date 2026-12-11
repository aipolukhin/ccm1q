/* 004954e2 next_path_element (READ: a ;-separated list cursor: the element's start and length given, the cursor after the ; (none at the end)) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
const char **__cdecl next_path_element(const char **cursor, const char **element, size_t *element_length) __asm__("FUN_004954e2");

const char **__cdecl next_path_element(const char **cursor, const char **element, size_t *element_length)
{
  char *separator; // [esp+Ch] [ebp-4h]

  *element = *cursor;
  separator = lib_strchr(*cursor, 59);
  if ( separator )
  {
    *element_length = separator - *cursor;
    *cursor = separator + 1;
    return (const char **)(separator + 1);
  }
  else
  {
    *element_length = lib_strlen(*cursor);
    *cursor = nullptr;
    return cursor;
  }
}
