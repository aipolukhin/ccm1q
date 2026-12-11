/* Inverse of gensym (004057f5), from its code: the number's octal digits, most significant
   first, in its buffer (ending at gensym_text_end); 0 is an internal error (report 0x229,
   which exits), so its "0" is never used.

   inv_gensym: the number from the digits (nonzero, no leading zero), or -1 when the text
   is not such digits. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_gensym(const char *text, unsigned int *number)
{
  unsigned int value = 0;
  int k;
  if ( text[0] < '1' || text[0] > '7' )
    return -1;
  for ( k = 0; text[k]; ++k )
  {
    if ( text[k] < '0' || text[k] > '7' || k >= 11 || (k == 10 && text[0] > '3') )
      return -1;
    value = value * 8 + (unsigned int)(text[k] - '0');
  }
  *number = value;
  return 0;
}
