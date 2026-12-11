/* Inverse of find_typedef_symbol (004897c9), from its code: (C++, opt_50: 0042af0c, a trap
   stub here: -1) the internal symbol of the name (ccm_find_internal_symbol with flags 0),
   the value it when none or a typedef (class 99 at +0x14), else 0.  So the trace (the one
   lookup with its value) is a member when the value is that rule's
   (inv_find_typedef_symbol_member: 1, or 0); the lookup's value is its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_typedef __asm__("DAT_004be690");
int inv_find_typedef_symbol_member(const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned char *symbol;
  if ( opt_50_typedef )
    return -1;
  if ( count != 1 || calls[0].kind != INV_DRIVER_FIND_SYMBOL || calls[0].a != 0 )
    return 0;
  symbol = (const unsigned char *)calls[0].value;
  return value == (const unsigned int *)(symbol && symbol[20] != 99 ? 0 : symbol);
}
