#include "compiler_abi.h"

extern int mode_stack_top;
int stack_top_mode(void)
{
  return *(unsigned int *)(mode_stack_top + 4);
}
