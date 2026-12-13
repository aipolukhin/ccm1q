#include "compiler_abi.h"
#include "frontend_scope.h"

extern SdsScopeEntry *scope_stack_top;
extern int scope_stack_base;
extern short scope_number;
int push_scope_same(short);
int reset_scope_stack(void)
{
  scope_stack_top = (SdsScopeEntry *)&scope_stack_base;
  scope_number = 0;
  return push_scope_same(0);
}
