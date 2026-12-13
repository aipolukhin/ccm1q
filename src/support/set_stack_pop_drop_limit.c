#include "compiler_abi.h"

extern int stack_pop_drop_limit;
int set_stack_pop_drop_limit(int limit)
{
  stack_pop_drop_limit = limit;
  return limit;
}
