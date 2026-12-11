/* Inverse of add_local_decl (00409acf), from its code: a new action (alloc_action) of kind
   18 with the declaration given at +0x18, put before the current block's tail
   (insert_action_before_tail, no flags), the value it.  So the declaration is the
   action's +0x18 (inv_add_local_decl: 1 and it in *declaration when the value is such an
   action linked so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_local_decl __asm__("DAT_004bd66c");
int inv_add_local_decl(const unsigned int *value, unsigned int *declaration)
{
  const unsigned int *previous;
  if ( !inv_alloc_action((const unsigned char *)value) || ((const unsigned char *)value)[21] != 18
       || !inv_insert_action_before_tail(current_block_local_decl, value, 0, &previous) )
    return 0;
  *declaration = value[6];
  return 1;
}
