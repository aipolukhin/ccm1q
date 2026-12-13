#include "compiler_abi.h"
extern unsigned int __cdecl allocate_block_scope(int *);
extern int function_block_scope;
extern int scope_stack_top;
extern int current_block_scope;
int begin_function_scope();

int begin_function_scope()
{
  allocate_block_scope(&function_block_scope);
  *(unsigned short *)(function_block_scope + 24) = *(unsigned short *)scope_stack_top;
  current_block_scope = function_block_scope;
  return function_block_scope;
}
