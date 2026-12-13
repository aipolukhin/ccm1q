#include "compiler_abi.h"
extern char *__cdecl lib_strrchr(const char *Str, int Ch);
char *__cdecl path_basename(char *path);

char *__cdecl path_basename(char *path)
{
  char *slash;
  char *backslash;
  char *colon;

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
