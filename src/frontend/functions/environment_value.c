#include "compiler_abi.h"
extern char *lib_getenv(const char *VarName);
char *environment_value(char *variable_name)
{
  return lib_getenv(variable_name);
}
