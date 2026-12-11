/* Inverse of begin_function_scope (0040ab24), from its code: a new 28-byte scope
   (allocate_block28_30: words 0, 1, 2 and 4 cleared) stored as the function block scope
   (DAT_004be880), its +0x18 halfword the scope stack top's first, the current block scope
   (DAT_004be878) it, the value it.  So both scope words before are lost (any); the value
   is such a scope (inv_begin_function_scope_holds: 1 when it is, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *function_scope_begin __asm__("DAT_004be880");
extern const unsigned int *current_scope_begin __asm__("DAT_004be878");
extern const short *scope_stack_top_begin __asm__("DAT_004bcc24");
int inv_begin_function_scope_holds(const unsigned int *value)
{
  return value == function_scope_begin && value == current_scope_begin && !value[0] && !value[1] && !value[2] && !value[4]
         && ((const short *)value)[12] == scope_stack_top_begin[0];
}
