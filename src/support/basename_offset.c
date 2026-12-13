#include "compiler_abi.h"
extern char *path_basename(char *Str);
int basename_offset(char *Str)
{
  return path_basename(Str) - Str;
}
