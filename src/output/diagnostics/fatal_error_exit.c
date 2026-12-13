#include "compiler_abi.h"

_Noreturn void fatal_exit(int);
_Noreturn void fatal_error_exit(void)
{
  fatal_exit(1);
}
