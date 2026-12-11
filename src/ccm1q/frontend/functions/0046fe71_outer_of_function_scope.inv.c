/* Inverse of outer_of_function_scope (0046fe71), from its code: the function block scope
   (DAT_004be880) mapped to its +4 word, any other value as it is.  So a value's
   preimages are itself when it is not the function scope, and the function scope when
   its +4 word is the value (inv_outer_of_function_scope_holds: 1 when the argument is
   one of them, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *function_block_scope_outer __asm__("DAT_004be880");
int inv_outer_of_function_scope_holds(const unsigned int *scope, const unsigned int *value)
{
  if ( scope == function_block_scope_outer )
    return (const unsigned int *)scope[1] == value;
  return value == scope;
}
