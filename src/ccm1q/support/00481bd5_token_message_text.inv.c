/* Inverse of token_message_text (00481bd5), from its code: copy_token_text of the token into
   token_message_buffer with room for 60 (at most 59 characters), the value the buffer.  So the
   buffer gives the token's text back, exactly or its first 59 characters
   (inv_copy_token_text's family; inv_token_message_text_holds: 1 when the value is the buffer
   and the token is of its family, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char token_message_buffer_inv[64] __asm__("DAT_004b9d58");
int inv_token_message_text_holds(const unsigned char *token, const char *value)
{
  InvTokenText family;
  if ( value != token_message_buffer_inv )
    return 0;
  return inv_copy_token_text(token_message_buffer_inv, (int)strlen(token_message_buffer_inv), 60, &family) && inv_copy_token_text_holds(&family, token);
}
