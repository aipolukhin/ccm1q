/* Inverse of scan_signed_decimal (004192ba), from its code: a token scanned in mode 2
   (ccm_scan_token) into a local record; a '-' (4) or '+' (3) is followed by another; a number
   (60) gives its decimal value (token_decimal_value with no limit, 0x7fffffff), negated after
   '-', into the word given; the value the last token's code.  So the trace (the scans of the
   one record, the value's read) gives the word and the value; the word before is any when
   written, else kept (inv_scan_signed_decimal_member: 1 with *written and the word in *word,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_scan_signed_decimal_member(short value, const InvDriverCall *calls, int count, int *written, unsigned int *word)
{
  int k = 0, negative = 0;
  unsigned int token;
  short code;
  *written = 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_SCAN_TOKEN || calls[0].b != 2 )
    return 0;
  token = calls[0].a, code = (short)calls[0].value;
  if ( code != 60 )
  {
    if ( code != 3 && code != 4 )
      return count == 1 && value == code;
    negative = code == 4;
    if ( count < 2 || calls[1].kind != INV_DRIVER_SCAN_TOKEN || calls[1].a != token || calls[1].b != 2 )
      return 0;
    k = 1, code = (short)calls[1].value;
    if ( code != 60 )
      return count == 2 && value == code;
  }
  if ( count != k + 2 || calls[k + 1].kind != INV_DRIVER_DECIMAL || calls[k + 1].a != token || calls[k + 1].b != 0x7fffffff || value != 60 )
    return 0;
  *written = 1, *word = negative ? -calls[k + 1].value : calls[k + 1].value;
  return 1;
}
