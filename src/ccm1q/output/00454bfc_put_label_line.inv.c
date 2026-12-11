/* Inverse of put_label_line (00454bfc), from its code: put_label (the '_' and the name),
   then a newline.

   inv_put_label_line: the name from the text printed (its length), or -1 when the text is
   not '_', a name and the newline. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_label_line(const char *text, char *name)
{
  static char label[2048];
  int n;
  for ( n = 0; text[n] && n < 2047; ++n )
    label[n] = text[n];
  if ( !n || text[n] || label[n - 1] != '\n' )
    return -1;
  label[n - 1] = 0;
  return inv_put_label(label, name);
}
