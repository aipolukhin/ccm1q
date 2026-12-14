/* Maintain lexical lookup floors and numbered scopes. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "frontend_scope.h"
#include "cxx_parse_state.h"

extern char str_blocks_nested_too_deep[];
extern SdsScopeEntry *scope_stack_top;
extern SdsScopeEntry scope_stack_limit;
short push_scope_entry(short scope_number, short lookup_floor);
extern short scope_number;
extern int scope_stack_base;

/* Push the scope number and lookup floor onto the lexical scope stack. */
short push_scope_entry(short scope_number, short lookup_floor)
{
  if (scope_stack_top == &scope_stack_limit)
    report_fatal_error(str_blocks_nested_too_deep);
  --scope_stack_top;
  scope_stack_top->scope_number = scope_number;
  scope_stack_top->lookup_floor = lookup_floor;
  return lookup_floor;
}

void push_scope_same(short scope_number)
{
  push_scope_entry(scope_number, scope_number);
}

void push_numbered_scope(void)
{
  push_scope_same(++scope_number);
}

void reset_scope_stack(void)
{
  scope_stack_top = (SdsScopeEntry *)&scope_stack_base;
  scope_number = 0;
  push_scope_same(0);
}
