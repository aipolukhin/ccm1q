/* Inverse of find_declared_symbol (00489843), from its code: (C++, opt_50: the class scopes,
   004308cc, a trap stub here, and typedefs: -1) the internal symbol with flags 1
   (ccm_find_internal_symbol), the value it.  So the trace (the one lookup) is a member when
   its flags are 1 and its value the value (inv_find_declared_symbol_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_declared __asm__("DAT_004be690");
int inv_find_declared_symbol_member(const unsigned int *value, const InvDriverCall *calls, int count)
{
  if ( opt_50_declared )
    return -1;
  return count == 1 && calls[0].kind == INV_DRIVER_FIND_SYMBOL && calls[0].a == 1 && calls[0].value == (unsigned int)value;
}
