#include "compiler_abi.h"
#include "frontend_scope.h"

extern int current_block_scope;

void leave_block_scope(int advance)
{
  int parent_scope = *(int *)current_block_scope;

  if (parent_scope)
    current_block_scope = parent_scope;
  if (advance)
    advance_counter();
}
