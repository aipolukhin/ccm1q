/* Forward CRT startup to the command-line argument parser. */
#include "compiler_abi.h"

int lib_setargv(void);
int crt_parse_arguments_thunk(void)
{
  return lib_setargv();
}
