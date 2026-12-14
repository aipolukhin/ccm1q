#include "compiler_abi.h"
#include "statement_allocation.h"

extern int stack_pop_drop_limit;
void set_stack_pop_drop_limit(int limit)
{
  stack_pop_drop_limit = limit;
}
