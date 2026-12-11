/* Inverse of encoded_record_words (004938d2), from its code: encoded_word_count of the header
   and words; with flag 0x8000 (+0x0a) one more, after the extra word count that word holds
   when the header's count (+2) is above it.  So the trace (encoded_word_count's record) and
   the header give the value (inv_encoded_record_words_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_encoded_record_words_holds(const unsigned char *header, const unsigned int *words, int value, const InvDriverCall *calls, int count)
{
  int n;
  if ( count != 1 || calls[0].kind != INV_DRIVER_ENCODED_COUNT || calls[0].a != (unsigned int)header || calls[0].b != (unsigned int)words )
    return 0;
  n = (int)calls[0].value;
  if ( header[11] & 0x80 )
  {
    if ( header[2] > n )
      n += (int)words[n];
    ++n;
  }
  return value == n;
}
