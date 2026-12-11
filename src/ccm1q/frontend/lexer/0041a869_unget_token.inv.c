/* Inverse of unget_token (0041a869), from its code: with a saved token DAT_004b73dc the
   step 00433916 of it (a trap stub here: no source, not followed, -1) and DAT_004bdc2c it;
   else the token words exchanged back (unget_token_words); then DAT_004b73d0 the word
   DAT_004bdc28 and the token position DAT_004be4d4 the word DAT_004b73d8, the value it.
   So the trace (the one unget_token_words call) and the words now are a member when so
   (inv_unget_token_member: 1, or 0); the two words before are lost (any). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int saved_token_unget __asm__("DAT_004b73dc");
extern int word_73d0_unget __asm__("DAT_004b73d0");
extern int word_dc28_unget __asm__("DAT_004bdc28");
extern int token_position_unget __asm__("DAT_004be4d4");
extern int word_73d8_unget __asm__("DAT_004b73d8");
int inv_unget_token_member(int value, const InvDriverCall *calls, int count)
{
  if ( saved_token_unget )
    return -1;
  return count == 1 && calls[0].kind == INV_DRIVER_UNGET_WORDS && word_73d0_unget == word_dc28_unget && token_position_unget == word_73d8_unget
         && value == word_73d8_unget;
}
