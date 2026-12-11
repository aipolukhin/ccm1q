/* Inverse of set_objref_life (0045164b), from its code: the context's use of the identity
   (find_rewrite_use, none made): its +0x14 the binding (one already set and another: the
   template error), the value the binding; none: 0.  So the value gives, by ways: (1) set:
   the use's +0x14 the binding (before 0 or it); (2) none: no use of the identity.  The
   ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_objref_life(const unsigned char *context, const void *identity, const unsigned int *binding, const unsigned int *value)
{
  const unsigned int *use;
  for ( use = *(const unsigned int *const *)(context + 0x1c); use; use = (const unsigned int *)use[0] )
    if ( !use[3] && (const void *)use[4] == identity )
      return value == binding && (const unsigned int *)use[5] == binding ? 1 : 0;
  return value ? 0 : 2;
}
