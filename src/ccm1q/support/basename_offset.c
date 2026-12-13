#include "compiler_abi.h"
extern char *__cdecl path_basename(char *Str);
int __cdecl basename_offset(char *Str);

int __cdecl basename_offset(char *Str)
{
  return path_basename(Str) - Str;
}
