#include "compiler_abi.h"

int push_scope_same(short);
extern short scope_number;
int push_numbered_scope(void)
{
  return push_scope_same(++scope_number);
}
