/* Inverse of put_internal_label_line (00454cc9), from its code: put_label_line of the
   number's gensym digits ("_<octal>\n").

   inv_put_internal_label_line: the number from the text printed (inv_put_label_line, then
   inv_gensym), or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_internal_label_line(const char *text, unsigned int *number)
{
  static char digits[2048];
  if ( inv_put_label_line(text, digits) < 0 )
    return -1;
  return inv_gensym(digits, number);
}
