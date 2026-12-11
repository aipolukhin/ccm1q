/* Inverse of find_flagged_symbol (00406dae), from its code: an indirection (19) is its
   operand's: 2 with the symbol when that gives 1, else 0; a variable (9) is its symbol (the
   node's +0x1c); an add (72) of a constant (8) and a variable either way is the variable's
   symbol; another node 0; for a symbol the value is 1 when its flags (+8) meet the mask, else
   0.  So the node, mask, value and the symbol written (when written) are a member when the
   rules give them (inv_find_flagged_symbol_holds: 1, or 0; the word not written any). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const unsigned int *symbol_of(const unsigned char *node)
{
  const unsigned char *left = *(const unsigned char *const *)(node + 28), *right = *(const unsigned char *const *)(node + 32);
  if ( node[10] == 9 )
    return *(const unsigned int *const *)(node + 28);
  if ( node[10] == 72 && left[10] == 8 && right[10] == 9 )
    return *(const unsigned int *const *)(right + 28);
  if ( node[10] == 72 && right[10] == 8 && left[10] == 9 )
    return *(const unsigned int *const *)(left + 28);
  return 0;
}
int inv_find_flagged_symbol_holds(const unsigned char *node, unsigned int mask, int value, int written, const unsigned int *symbol)
{
  const unsigned int *found;
  int depth;
  for ( depth = 0; node[10] == 19; ++depth )   /* (an indirection's chain: the innermost one's 1 gives 2 at each level) */
    node = *(const unsigned char *const *)(node + 28);
  found = symbol_of(node);
  if ( !found )
    return value == 0 && !written;
  if ( depth == 0 )
    return written && symbol == found && value == ((found[2] & mask) != 0);
  if ( !(found[2] & mask) )   /* (the inner value 0: none passed out above it) */
    return value == 0 && !written;
  return value == (depth == 1 ? 2 : 0) && written == (depth == 1) && (!written || symbol == found);
}
