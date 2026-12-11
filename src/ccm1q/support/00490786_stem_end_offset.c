/* 00490786 stem_end_offset (READ: the offset of a path's base name's last . (its end when none)) */
#include "ccm1q_raw.h"
extern char *__cdecl path_basename(char *Str) __asm__("FUN_004906eb");
extern char *__cdecl lib_strrchr(const char *Str, int Ch) __asm__("_strrchr");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
int __cdecl stem_end_offset(char *path) __asm__("FUN_00490786");

int __cdecl stem_end_offset(char *path)
{
  const char *base_name; // [esp+Ch] [ebp-8h]
  char *stem_end; // [esp+10h] [ebp-4h]

  base_name = path_basename(path);
  stem_end = lib_strrchr(base_name, 46);
  if ( !stem_end )
    stem_end = lib_strchr(base_name, 0);
  return stem_end - path;
}
