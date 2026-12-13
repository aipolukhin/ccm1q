#include "compiler_abi.h"
extern short push_scope_entry(short scope_number, short lookup_floor);
int push_scope_same(short scope_number)
{
  return push_scope_entry(scope_number, scope_number);
}
