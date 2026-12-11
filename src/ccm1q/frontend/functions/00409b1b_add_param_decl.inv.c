/* Inverse of add_param_decl (00409b1b), from its code: a new action (alloc_action) of kind
   19 with the symbol at +0x18, the symbol's +0x28 the word, put before the current block's
   (DAT_004bd66c) tail (insert_action_before_tail, no flags), the value it.  So the value
   is such an action of the symbol, the symbol's +0x28 the word, linked so (the symbol's
   +0x28 before lost; inv_add_param_decl_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *current_block_param_decl __asm__("DAT_004bd66c");
int inv_add_param_decl_holds(const unsigned int *symbol, unsigned int word, const unsigned int *value)
{
  const unsigned int *previous;
  return inv_alloc_action((const unsigned char *)value) && ((const unsigned char *)value)[21] == 19 && (const unsigned int *)value[6] == symbol && symbol[10] == word
         && inv_insert_action_before_tail(current_block_param_decl, value, 0, &previous);
}
