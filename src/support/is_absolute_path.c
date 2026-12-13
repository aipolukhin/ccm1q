#include "compiler_abi.h"
extern char *lib_strrchr(const char *Str, int Ch);
int is_absolute_path(char *path)
{
  char *colon;

  if ( *path == 47 )
    return 1;
  if ( *path == 92 )
    return 1;
  colon = lib_strrchr(path, 58);
  return colon && (colon[1] == 92 || colon[1] == 47);
}
