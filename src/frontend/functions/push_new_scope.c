#include "compiler_abi.h"
#include "frontend_scope.h"

short push_scope_entry(short, short);
extern short scope_number;
extern SdsScopeEntry *scope_stack_top;
short push_new_scope(void)
{
  return push_scope_entry(++scope_number, scope_stack_top->lookup_floor);
}
