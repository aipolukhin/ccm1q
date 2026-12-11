/* Inverse of unget_token_words (0041ba01), from its code: (the flag DAT_004be4d2 set: the
   template error) the words DAT_004a2e1c and DAT_004b7428 exchanged, the flag set, the
   value the first's old word.  So before: the flag 0, the first word the value (the
   second's now), the second word the first's now (inv_unget_token_words: 1 with them,
   0 when the flag or the second word now cannot be the call's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char unget_flag_token __asm__("DAT_004be4d2");
extern int first_word_token __asm__("DAT_004a2e1c");
extern int second_word_token __asm__("DAT_004b7428");
int inv_unget_token_words(int value, int *first_before, int *second_before)
{
  if ( unget_flag_token != 1 || second_word_token != value )
    return 0;
  *first_before = value, *second_before = first_word_token;
  return 1;
}
