#include "compiler_abi.h"
extern int push_scope_same(short);
extern short scope_number;
int push_numbered_scope()
{
  return push_scope_same(++scope_number);
}
