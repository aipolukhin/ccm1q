#include "compiler_abi.h"
#include "driver_source.h"

char *lib_strrchr(const char *Str, int Ch);
int is_absolute_path(const char *path)
{
  char *colon;

  if (*path == '/' || *path == '\\')
    return 1;
  colon = lib_strrchr(path, ':');
  return colon && (colon[1] == '/' || colon[1] == '\\');
}
