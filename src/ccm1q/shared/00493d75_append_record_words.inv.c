/* Inverse of append_record_words (00493d75), from its code: the header's words
   (encoded_record_words) and the extra words (their trailing zero words dropped) past 64:
   0, nothing written; else for extra words left the header's words padded with zeros up
   to its encoded words, then the extra words appended (the count +2 the end); the value 1.
   So the trace (encoded_record_words' records) and the words after give the count before:
   the count now less the extra words when there were some, any count from which the words
   up to the encoded ones are zero (the padding: their values before any); the count now
   when nothing was appended (inv_append_record_words: 1 with the counts before as
   [*low, *high], 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_append_record_words(const unsigned char *header, const unsigned int *words, const unsigned int *extra, int extra_count, int value,
                            const InvDriverCall *calls, int count, int *low, int *high)
{
  int encoded, kept = extra_count, k;
  if ( count < 1 || calls[0].kind != INV_DRIVER_ENCODED_RECORD || calls[0].a != (unsigned int)header || calls[0].b != (unsigned int)words )
    return 0;
  encoded = (int)calls[0].value;
  if ( encoded + extra_count > 64 )
  {
    *low = *high = header[2];
    return count == 1 && value == 0;
  }
  while ( kept && !extra[kept - 1] )
    --kept;
  if ( value != 1 )
    return 0;
  if ( !kept )
  {
    *low = *high = header[2];
    return count == 1;
  }
  if ( count != 2 || calls[1].kind != INV_DRIVER_ENCODED_RECORD || (int)calls[1].value != encoded || header[2] != encoded + kept )
    return 0;
  for ( k = 0; k < kept; ++k )
    if ( words[encoded + k] != extra[k] )
      return 0;
  for ( *high = encoded, *low = encoded; *low > 0 && !words[*low - 1]; --*low )   /* (the padding: zero words below the encoded ones) */
    ;
  return 1;
}
