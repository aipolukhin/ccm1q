/* Inverse of peep_put_label_field (004833eb), from its code: a newline first when a label
   is dangling (DAT_004bc462, cleared), then the line's characters up to its first tab;
   returns whether that field is nonempty.

   inv_peep_put_label_field: from the text printed and the dangling flag before the call,
   the label field (the line's start up to its tab; the rest of the line is not printed),
   or -1 when the text cannot come from the call. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_peep_put_label_field(const char *text, int dangling, char *field)
{
  int k = 0, n;
  if ( dangling )
  {
    if ( text[0] != '\n' )
      return -1;
    k = 1;
  }
  for ( n = 0; text[k + n]; ++n )
  {
    if ( text[k + n] == '\t' )
      return -1;           /* the field ends before the tab */
    field[n] = text[k + n];
  }
  field[n] = 0;
  return n;
}
