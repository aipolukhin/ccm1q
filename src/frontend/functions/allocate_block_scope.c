#include "compiler_abi.h"
#include "frontend_scope.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;

SdsBlockScope *allocate_block_scope(void)
{
  SdsBlockScope *scope = (SdsBlockScope *)bufd_ptrs(block_part_pool, sizeof(*scope));
  scope->parent = 0;
  scope->first_child = 0;
  scope->next_sibling = 0;
  scope->statements = 0;
  return scope;
}
