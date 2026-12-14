#include "compiler_abi.h"
#include "driver_source.h"

char *lib_getenv(const char *VarName);
char *environment_value(const char *variable_name)
{
  return lib_getenv(variable_name);
}
