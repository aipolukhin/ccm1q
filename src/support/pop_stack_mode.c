#include "compiler_abi.h"
#include "frontend_scope.h"

int pop_stack_mode(void)
{
  if (mode_stack_top->previous)
    mode_stack_top = mode_stack_top->previous;
  return 1;
}
