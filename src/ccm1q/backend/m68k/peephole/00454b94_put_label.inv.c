/* Inverse of put_label (00454b94), from its code: '_' and then the name to asm_output.

   inv_put_label: the name from the text printed (its length), or -1 when the text does not
   begin with the '_'. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_label(const char *text, char *name)
{
  int n;
  if ( text[0] != '_' )
    return -1;
  for ( n = 0; (name[n] = text[1 + n]); ++n )
    ;
  return n;
}
