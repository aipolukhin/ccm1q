#include "compiler_abi.h"
#include "frontend_scope.h"

SdsBlockScope *outer_of_function_scope(SdsBlockScope *scope)
{
  if (function_block_scope == scope)
    return function_block_scope->first_child;
  return scope;
}
