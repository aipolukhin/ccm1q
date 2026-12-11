/* Inverse of enter_block_scope (0040ab60), from its code: (with the flag push_numbered_scope)
   a new 28-byte scope (allocate_block28_30: words 0, 1, 2 and 4 cleared) whose +0 is the
   current block scope (DAT_004be878), its +0x18 halfword the scope stack top's first, put
   last on that scope's children (+4, by +8), the current scope it, the value it.  So the
   scope before is the value's +0 and the value is the last of its children, fresh
   (inv_enter_block_scope: 1 with *scope_before, 0 not); the push is its own inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_scope_enter __asm__("DAT_004be878");
extern const short *scope_stack_top_enter __asm__("DAT_004bcc24");
int inv_enter_block_scope(const unsigned int *value, const unsigned int **scope_before)
{
  const unsigned int *parent = (const unsigned int *)value[0], *child;
  if ( value != current_scope_enter || !parent || value[1] || value[2] || value[4] || ((const short *)value)[12] != scope_stack_top_enter[0] )
    return 0;
  for ( child = (const unsigned int *)parent[1]; child && child[2]; child = (const unsigned int *)child[2] )
    ;
  *scope_before = parent;
  return child == value;
}
