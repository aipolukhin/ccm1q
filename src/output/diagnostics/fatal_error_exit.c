#include "compiler_abi.h"
extern _Noreturn void fatal_exit(int);
_Noreturn void fatal_error_exit()
{
  fatal_exit(1);
}
