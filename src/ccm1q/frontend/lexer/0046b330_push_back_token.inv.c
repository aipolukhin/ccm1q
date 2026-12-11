/* Inverse of push_back_token (0046b330), from its code: the 56-byte token copied into
   pushed_back_token, token_pushed_back set, diagnostic_position and the value the previous
   token's line (previous_token_line); a token already pushed back first the template error
   "ptokpush" (its call in the caller's trace: the flag before).  So the state after gives the
   token (inv_push_back_token: 1 with the token's bytes, 0 when the flag, the position or the
   value is not the code's). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_push_back_token(const unsigned char *pushed, int flag_after, int position_after, int previous_line, int value, unsigned char *token)
{
  if ( flag_after != 1 || position_after != previous_line || value != previous_line )
    return 0;
  memcpy(token, pushed, 56);
  return 1;
}
