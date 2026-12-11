/* Inverse of find_binding_at (004047fd), from its code: the owner's first (+0x58) or second
   (+0x5c) binding list (by +4); with a position (not -1) the first binding without a
   statement bitmap or whose bitmap has the position (bv_test).  So the value is read by
   the same walk (inv_find_binding_at_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_find_binding_at_holds(const unsigned char *owner, unsigned int position, int selector, const unsigned int *value)
{
  const unsigned int *binding = *(const unsigned int *const *)(owner + (selector ? 0x58 : 0x5c));
  if ( position != 0xffffffffu )
    for ( ; binding; binding = (const unsigned int *)binding[1] )
      if ( !binding[11] || inv_bv_test_holds((const unsigned int *)binding[11], position, 1) == 1 )
        break;
  return binding == value;
}
