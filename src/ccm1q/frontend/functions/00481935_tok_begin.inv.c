/* Inverse of tok_begin (00481935), from its code: the flag DAT_004bc1dc cleared
   (reset_flag_004bc1dc), the tokenizer's position DAT_004b9d54, end DAT_004b9d50 and quote
   byte DAT_004be892 set to the arguments, the value the quote.  So the words before are
   lost (any); the words now are the arguments, the flag 0 and the value the quote byte
   (inv_tok_begin_holds: 1 when they are, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char flag_tok_begin __asm__("DAT_004bc1dc");
extern int position_tok_begin __asm__("DAT_004b9d54");
extern int end_tok_begin __asm__("DAT_004b9d50");
extern char quote_tok_begin __asm__("DAT_004be892");
int inv_tok_begin_holds(int position, int end, char quote, char value)
{
  return !flag_tok_begin && position_tok_begin == position && end_tok_begin == end && quote_tok_begin == quote && value == quote;
}
