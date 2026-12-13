#include "compiler_abi.h"
#include "frontend_scope.h"

extern SdsScopeEntry *scope_stack_top;
void advance_scope_stack(void)
{
  ++scope_stack_top;
}
