#include "compiler_abi.h"
extern char *path_basename(char *Str);
extern char *lib_strrchr(const char *Str, int Ch);
extern char *lib_strchr(const char *Str, int Val);
int stem_end_offset(char *path)
{
  const char *base_name;
  char *stem_end;

  base_name = path_basename(path);
  stem_end = lib_strrchr(base_name, 46);
  if ( !stem_end )
    stem_end = lib_strchr(base_name, 0);
  return stem_end - path;
}
