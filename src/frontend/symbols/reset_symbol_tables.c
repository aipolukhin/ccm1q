#include "compiler_abi.h"
extern char object_mode;
extern int saved_register_bytes;
extern int object_mode_depth;
extern int scope_stack_base;
extern int reset_scope_stack(void);
extern int internal_symbol_head;
extern int internal_symbol_tail;
extern int identifier_buckets[256];
extern int __cdecl vfree(char *, unsigned int);
extern void *symbol_pool;
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *node_pool;
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern void *ccm1q_ref_type_part_pool;
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *, int);
extern int clear_derivation_cache();
int reset_symbol_tables();

int reset_symbol_tables()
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
  vfree((char *)ccm1q_ref_type_part_pool, 0);
  allocate_derivation_table(&output, 1);
  return clear_derivation_cache();
}
