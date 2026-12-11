/* Inverse of peep_flush_pending_label (00466f53), from its code: a nonempty pending label
   (peep_pending_label, DAT_004b89a8) is printed as it is and emptied.

   inv_peep_flush_pending_label: the pending label from the text printed (an empty text: it
   was empty); its length. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_peep_flush_pending_label(const char *text, char *pending)
{
  int n;
  for ( n = 0; (pending[n] = text[n]); ++n )
    ;
  return n;
}
