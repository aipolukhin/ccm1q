#include "compiler_abi.h"
extern int scope_stack_top;
void advance_scope_stack();

void advance_scope_stack()
{
  scope_stack_top += 4;
}
