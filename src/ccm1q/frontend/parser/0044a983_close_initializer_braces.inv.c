/* Inverse of close_initializer_braces (0044a983), from its code: for an open brace an
   optional ',' (44) is taken (next_token, pushed back otherwise: unget_token) and a '}' (40)
   must follow (next_token; another is pushed back and "too many initializers" reported: a
   trap stub, -1); without one nothing.  So the trace gives the flag
   (inv_close_initializer_braces_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_close_initializer_braces_member(int open_brace, const InvDriverCall *calls, int count)
{
  int k = 1;
  if ( !open_brace )
    return count == 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  if ( calls[0].value != 44 )
  {
    if ( count < 2 || calls[1].kind != INV_DRIVER_UNGET_TOKEN )
      return 0;
    k = 2;
  }
  if ( k >= count || calls[k].kind != INV_DRIVER_NEXT_TOKEN )
    return 0;
  if ( calls[k].value != 40 )
    return k + 2 == count && calls[k + 1].kind == INV_DRIVER_UNGET_TOKEN ? -1 : 0;
  return count == k + 1;
}
