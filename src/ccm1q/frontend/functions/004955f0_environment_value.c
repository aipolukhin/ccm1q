/* 004955f0 environment_value (READ: getenv of the name (C runtime)) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_getenv(const char *VarName) __asm__("FID_conflict:__getenv_lk");
char *__cdecl environment_value(char *variable_name) __asm__("FUN_004955f0");

char *__cdecl environment_value(char *variable_name)
{
  return lib_getenv(variable_name);
}
