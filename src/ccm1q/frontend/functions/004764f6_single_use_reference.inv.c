/* Inverse of single_use_reference (004764f6), from its code: 0 for an item without +4 whose
   block (+0x0c) starts with kind 7 (+0x24); else along its uses (+0x1c, by +0) the counted
   ones: a class use (+0x0c) with +0x26 nonzero, a plain one with +0x21 nonzero; a second
   counted one, or a count above 1 (+0x26 signed, +0x21 unsigned), 0; one 1, none 0.  The
   state is not changed, so the value is read by the same rule
   (inv_single_use_reference_holds: 1 when it is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
static int rule(const unsigned int *item)
{
  const unsigned int *use, *one = 0;
  if ( !item[1] && ((const unsigned char *)item[3])[36] == 7 )
    return 0;
  for ( use = (const unsigned int *)item[7]; use; use = (const unsigned int *)use[0] )
  {
    if ( use[3] && ((const unsigned char *)use)[38] )
    {
      if ( ((const signed char *)use)[38] > 1 || one )
        return 0;
      one = use;
    }
    if ( !use[3] && ((const unsigned char *)use)[33] )
    {
      if ( ((const unsigned char *)use)[33] > 1 || one )
        return 0;
      one = use;
    }
  }
  return one != 0;
}
int inv_single_use_reference_holds(const unsigned int *item, int value)
{
  return value == rule(item);
}
