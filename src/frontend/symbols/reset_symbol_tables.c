#include "compiler_abi.h"
#include "memory_options.h"

extern char object_mode;
extern int saved_register_bytes;
extern int object_mode_depth;
extern int scope_stack_base;
int reset_scope_stack(void);
extern int internal_symbol_head;
extern int internal_symbol_tail;
extern int identifier_buckets[256];
int vfree(char *, unsigned int);
extern SdsVirtualPool *symbol_pool;
extern SdsVirtualPool *node_pool;
SdsExpression **node_allocate(SdsExpression **output);
extern SdsVirtualPool *type_part_pool;
unsigned int *allocate_derivation_table(unsigned int *, int);
int clear_derivation_cache(void);
int reset_symbol_tables(void)
{
  int i;
  SdsExpression *output;

  object_mode = 0;
  saved_register_bytes = 0;
  object_mode_depth = 0;
  scope_stack_base = 0;
  reset_scope_stack();
  internal_symbol_head = 0;
  internal_symbol_tail = 0;
  for ( i = 0; i < 256; ++i )
    identifier_buckets[i] = 0;
  vfree((char *)symbol_pool, 0);
  output = (SdsExpression *)bufd_ptrs(symbol_pool, 52);
  vfree((char *)node_pool, 0);
  node_allocate(&output);
  vfree((char *)type_part_pool, 0);
  allocate_derivation_table(&output, 1);
  return clear_derivation_cache();
}
