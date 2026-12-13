#include "compiler_abi.h"
extern void __noreturn fatal_exit(int);
void __noreturn fatal_error_exit()
{
  fatal_exit(1);
}
