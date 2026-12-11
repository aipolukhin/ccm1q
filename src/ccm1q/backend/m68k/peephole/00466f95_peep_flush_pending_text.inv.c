/* Inverse of peep_flush_pending_text (00466f95), from its code: a nonempty pending text
   (peep_pending_text, DAT_004b88a8) is printed as it is and emptied.

   inv_peep_flush_pending_text: the pending text from the text printed (an empty text: it
   was empty); its length. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_peep_flush_pending_text(const char *text, char *pending)
{
  int n;
  for ( n = 0; (pending[n] = text[n]); ++n )
    ;
  return n;
}
