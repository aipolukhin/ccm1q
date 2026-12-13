#include "compiler_abi.h"
extern int mode_stack_top;
int stack_top_mode();

int stack_top_mode()
{
  return *(unsigned int *)(mode_stack_top + 4);
}
