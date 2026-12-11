/* Inverse of put_signed_number (004546f6), from its code: the number as format_number spells
   it signed ('-' and the magnitude for a negative one) written to asm_output; the value the
   stream check's.  So the text is format_number's spelling and a text without '-' a number
   below 0x80000000 (inv_put_signed_number: the number, the characters read, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_signed_number(const char *text, unsigned int *number)
{
  int value, n;
  if ( (n = inv_format_number(text, &value)) < 0 || (text[0] != '-' && value < 0) )
    return -1;
  *number = (unsigned int)value;
  return n;
}
