#include "compiler_abi.h"

extern int function_block_scope;
int outer_of_function_scope(int scope)
{
  if ( function_block_scope == scope )
    return *(unsigned int *)(function_block_scope + 4);
  else
    return scope;
}
