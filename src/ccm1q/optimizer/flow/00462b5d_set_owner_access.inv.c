/* Inverse of set_owner_access (00462b5d), from its code: an owner (none: nothing) gets the
   kind byte (+0x30) and the pair (+0x38, +0x3c: its two words); kind 18 also the owner of
   the expression (ccm_get_expression_owner under the owner's flag 4 (+0x14) and its source
   record (+0x24)) in +0x34 and in the expression's +0xc, itself given kind 16, the second
   pair and no expression (recursively: +0x34 0); another kind +0x34 0.  So the owner
   after gives the arguments and the state: its kind, pair, and for 18 the expression
   owner's (by inv_ccm_get_expression_owner's ways); the four words before any (the
   expression's +0xc too).  The ways (1 without kind 18), 0 when the state is not so. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int set_so(const unsigned char *owner, int kind, const unsigned int *pair)
{
  return owner[48] == (unsigned char)kind && *(const unsigned int *)(owner + 56) == pair[0] && *(const unsigned int *)(owner + 60) == pair[1];
}

int inv_set_owner_access(const unsigned char *owner, int kind, const unsigned int *pair, const InvNode *expression, const unsigned int *second_pair)
{
  const unsigned char *inner;
  int ways;
  if ( !owner )
    return 1;
  if ( !set_so(owner, kind, pair) )
    return 0;
  if ( (char)kind != 18 )
    return !*(const unsigned int *)(owner + 52);
  inner = *(const unsigned char *const *)(owner + 52);
  if ( expression->unknown_0c != (unsigned int)inner )
    return 0;
  ways = inv_ccm_get_expression_owner(expression, owner[20] & 4, *(const void *const *)(owner + 36), (const unsigned int *)inner);
  if ( inner && !(set_so(inner, 16, second_pair) && !*(const unsigned int *)(inner + 52)) )
    return 0;
  return ways;
}
