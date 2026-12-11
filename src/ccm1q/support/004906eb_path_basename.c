/* 004906eb path_basename (READ: the part of a path after its last /, then after the last \\ in that, then after the last : in that) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strrchr(const char *Str, int Ch) __asm__("_strrchr");
char *__cdecl path_basename(char *path) __asm__("FUN_004906eb");

char *__cdecl path_basename(char *path)
{
  char *slash; // [esp+Ch] [ebp-4h]
  char *backslash; // [esp+Ch] [ebp-4h]
  char *colon; // [esp+Ch] [ebp-4h]

  slash = lib_strrchr(path, 47);
  if ( slash )
    path = slash + 1;
  backslash = lib_strrchr(path, 92);
  if ( backslash )
    path = backslash + 1;
  colon = lib_strrchr(path, 58);
  if ( colon )
    return colon + 1;
  return path;
}
