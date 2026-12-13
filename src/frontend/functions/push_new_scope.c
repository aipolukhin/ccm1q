#include "compiler_abi.h"

short push_scope_entry(short, short);
extern short scope_number;
extern int scope_stack_top;
short push_new_scope(void)
{
  return push_scope_entry(++scope_number, *(unsigned short *)(scope_stack_top + 2));
}
