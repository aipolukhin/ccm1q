/* Inverse of hex_digits (0048f44a), from its code: the `digits` low hex digits of the
   number (hex_digit each), most significant first, in the buffer before hex_digits_end;
   hex_overflow is whether digits were left over (the number shifted by 4 * digits).

   inv_hex_digits: the number's low 4 * digits bits from the text (each digit by
   inv_hex_digit); 1 when the overflow flag says the number had more (its higher bits
   unknown, not zero), 0 when it had none, -1 when the text is not `digits` digits. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_hex_digits(const char *text, int digits, int overflow, unsigned int *low_bits)
{
  unsigned int value = 0;
  int k, d;
  for ( k = 0; k < digits; ++k )
  {
    if ( (d = inv_hex_digit((unsigned char)text[k])) < 0 )
      return -1;
    value = value << 4 | (unsigned int)d;
  }
  if ( text[digits] )
    return -1;
  *low_bits = value;
  return overflow != 0;
}
