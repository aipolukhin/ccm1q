/* Inverse of token_decimal_value (00481a0b), from its code: along the token's text (+0x10,
   then the +0x0c cells' text from +4) each character a digit (below 0x80, the runtime's
   ctype table PTR_DAT_004b6310 bit 4 when DAT_004b651c is at most 1; else __isctype: not
   followed, -1) whose value (ccm_digit_values DAT_004becc0) is added to ten times the
   number, the number above the limit or a non-digit giving 0; the text's end the number.
   The state is not changed, so the value is read by the same rule
   (inv_token_decimal_value_holds: 1 when it is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int multibyte_limit_decimal __asm__("DAT_004b651c");
extern const unsigned short *ctype_table_decimal __asm__("PTR_DAT_004b6310");
extern unsigned char digit_values_decimal[256] __asm__("DAT_004becc0");
int inv_token_decimal_value_holds(const unsigned char *token, unsigned int limit, unsigned int value)
{
  const unsigned char *at = token + 16;
  const unsigned int *cells = *(const unsigned int *const *)(token + 12);
  unsigned int number = 0;
  if ( multibyte_limit_decimal > 1 )
    return -1;
  for ( ;; )
  {
    signed char c;
    if ( !*at && !cells )
      return value == number;
    if ( !*at )
      at = (const unsigned char *)(cells + 1), cells = (const unsigned int *)cells[0];
    c = (signed char)*at;
    if ( (unsigned int)(int)c >= 0x80 || !(ctype_table_decimal[c] & 4) )
      return value == 0;
    number = digit_values_decimal[(unsigned char)c] + 10 * number;
    if ( number > limit )
      return value == 0;
    ++at;
  }
}
