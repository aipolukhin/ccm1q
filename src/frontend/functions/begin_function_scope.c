#include "compiler_abi.h"
#include "frontend_scope.h"

extern SdsScopeEntry *scope_stack_top;

SdsBlockScope *begin_function_scope(void)
{
  SdsBlockScope *scope = allocate_block_scope();
  function_block_scope = scope;
  scope->scope_number = scope_stack_top->scope_number;
  current_block_scope = scope;
  return scope;
}
