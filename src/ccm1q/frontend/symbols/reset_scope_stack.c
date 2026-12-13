#include "compiler_abi.h"
extern int scope_stack_top;
extern int scope_stack_base;
extern short scope_number;
extern int __cdecl push_scope_same(short);
int reset_scope_stack();

int reset_scope_stack()
{
  scope_stack_top = (int)&scope_stack_base;
  scope_number = 0;
  return push_scope_same(0);
}
