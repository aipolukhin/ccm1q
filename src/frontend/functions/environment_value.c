#include "compiler_abi.h"
extern char *__cdecl lib_getenv(const char *VarName);
char *__cdecl environment_value(char *variable_name);

char *__cdecl environment_value(char *variable_name)
{
  return lib_getenv(variable_name);
}
