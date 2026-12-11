/* Inverse of binding_or_lookup (00452f62), from its code: the binding given when there is
   one or no use, else the owner's first-list binding at the position the use's +0x18
   record's +0x18 (find_binding_at, list 1).  So the value is the given binding or read by
   find_binding_at's inverse (inv_binding_or_lookup_holds: 1 when it is the call's, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_binding_or_lookup_holds(const unsigned int *use, const unsigned char *owner, const unsigned int *binding, const unsigned int *value)
{
  if ( binding || !use )
    return value == binding;
  return inv_find_binding_at_holds(owner, ((const unsigned int *)use[6])[6], 1, value) == 1;
}
