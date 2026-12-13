#include "compiler_abi.h"
extern short __cdecl push_scope_entry(short scope_number, short lookup_floor);
int __cdecl push_scope_same(short scope_number);

int __cdecl push_scope_same(short scope_number)
{
  return push_scope_entry(scope_number, scope_number);
}
