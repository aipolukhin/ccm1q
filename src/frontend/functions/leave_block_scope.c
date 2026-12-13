#include "compiler_abi.h"
#include "frontend_scope.h"

void leave_block_scope(int advance)
{
  SdsBlockScope *parent = current_block_scope->parent;
  if (parent)
    current_block_scope = parent;
  if (advance)
    advance_counter();
}
