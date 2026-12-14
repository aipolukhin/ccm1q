#include "frontend_scope.h"
#include "compiler_abi.h"

extern short scope_number;
void push_numbered_scope(void)
{
  push_scope_same(++scope_number);
}
