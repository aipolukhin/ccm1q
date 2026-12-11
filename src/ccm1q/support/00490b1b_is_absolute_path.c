/* 00490b1b is_absolute_path (READ: a path beginning with / or \\, or with / or \\ after its last :) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strrchr(const char *Str, int Ch) __asm__("_strrchr");
BOOL __cdecl is_absolute_path(char *path) __asm__("FUN_00490b1b");

BOOL __cdecl is_absolute_path(char *path)
{
  char *colon; // [esp+Ch] [ebp-4h]

  if ( *path == 47 )
    return 1;
  if ( *path == 92 )
    return 1;
  colon = lib_strrchr(path, 58);
  return colon && (colon[1] == 92 || colon[1] == 47);
}
