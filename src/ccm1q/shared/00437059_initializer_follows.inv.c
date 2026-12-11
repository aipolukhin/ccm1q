/* Inverse of initializer_follows (00437059), from its code: in C (opt_50 off) the next token
   (peek_token) is '=' (11); under opt_50 a pending constructor initializer gives 1, else
   '=' or '(' (13).  So the trace (the peek's record) gives the value
   (inv_initializer_follows_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_follows __asm__("DAT_004be690");
extern int cxx_constructor_initializer_follows __asm__("DAT_004bdc10");
int inv_initializer_follows_member(int value, const InvDriverCall *calls, int count)
{
  int token;
  if ( opt_50_dialect_follows && cxx_constructor_initializer_follows )
    return count == 0 && value == 1;
  if ( count != 1 || calls[0].kind != INV_DRIVER_PEEK_TOKEN )
    return 0;
  token = (int)calls[0].value;
  return value == (opt_50_dialect_follows ? token == 11 || token == 13 : token == 11);
}
