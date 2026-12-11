/* Inverse of make_symbol_101 (00454f77), from its code: an internal symbol without a name
   of class 101, not hashed (ccm_create_internal_symbol), its +4 the word given; the value
   the word.  So the trace is that one creation and the symbol made holds the word now,
   the value it (inv_make_symbol_101_member: 1, or 0); the creation's effects are its
   inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_symbol_101_member(int value, const InvDriverCall *calls, int count)
{
  const unsigned int *symbol;
  if ( count != 1 || calls[0].kind != INV_DRIVER_CREATE_SYMBOL || calls[0].b || calls[0].c != 101 || calls[0].d )
    return 0;
  symbol = (const unsigned int *)calls[0].value;
  return symbol && (int)symbol[1] == value;
}
