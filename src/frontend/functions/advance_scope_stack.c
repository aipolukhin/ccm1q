#include "compiler_abi.h"

extern int scope_stack_top;
void advance_scope_stack(void)
{
  scope_stack_top += 4;
}
