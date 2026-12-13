#include "compiler_abi.h"
extern int mode_stack_top;
int pop_stack_mode();

int pop_stack_mode()
{
  if ( *(unsigned int *)mode_stack_top )
    mode_stack_top = *(unsigned int *)mode_stack_top;
  return 1;
}
