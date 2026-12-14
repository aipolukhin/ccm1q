#include "compiler_abi.h"
#include "frontend_scope.h"

short push_scope_entry(short scope_number, short lookup_floor);
void push_scope_same(short scope_number)
{
  push_scope_entry(scope_number, scope_number);
}
