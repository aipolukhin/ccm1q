#include "compiler_abi.h"
#include "frontend_scope.h"

extern SdsScopeEntry *scope_stack_top;

int push_numbered_scope(void);

SdsBlockScope *enter_block_scope(int number_it)
{
  if (number_it)
    push_numbered_scope();

  SdsBlockScope *scope = allocate_block_scope();
  SdsBlockScope *parent = current_block_scope;
  scope->parent = parent;
  scope->scope_number = scope_stack_top->scope_number;

  SdsBlockScope **child = &parent->first_child;
  while (*child)
    child = &(*child)->next_sibling;
  *child = scope;
  current_block_scope = scope;
  return scope;
}
