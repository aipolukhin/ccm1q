/* 00490767 basename_offset (READ: the offset of a path's base name (path_basename)) */
#include "ccm1q_raw.h"
extern char *__cdecl path_basename(char *Str) __asm__("FUN_004906eb");
int __cdecl basename_offset(char *Str) __asm__("FUN_00490767");

int __cdecl basename_offset(char *Str)
{
  return path_basename(Str) - Str;
}
