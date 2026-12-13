#include "compiler_abi.h"
#include "frontend_scope.h"

unsigned int allocate_block_scope(int *);
extern int function_block_scope;
extern SdsScopeEntry *scope_stack_top;
extern int current_block_scope;
int begin_function_scope(void)
{
  allocate_block_scope(&function_block_scope);
  *(unsigned short *)(function_block_scope + 24) = scope_stack_top->scope_number;
  current_block_scope = function_block_scope;
  return function_block_scope;
}
