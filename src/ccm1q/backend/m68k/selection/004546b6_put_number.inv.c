/* Inverse of put_number (004546b6), from its code: format_number unsigned to asm_output.
   So the number by inv_format_number, without its '-' (the unsigned spelling has none). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_number(const char *text, unsigned int *number)
{
  int value, n;
  if ( text[0] == '-' || (n = inv_format_number(text, &value)) < 0 )
    return -1;
  *number = (unsigned int)value;
  return n;
}
