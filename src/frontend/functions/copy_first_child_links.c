#include "compiler_abi.h"
#include "frontend_scope.h"

void copy_first_child_links(SdsBlockScope *scope)
{
  for (; scope; scope = scope->next_sibling) {
    scope->next_child = scope->first_child;
    copy_first_child_links(scope->first_child);
  }
}
