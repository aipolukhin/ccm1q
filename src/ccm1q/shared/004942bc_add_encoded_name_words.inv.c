/* Inverse of add_encoded_name_words (004942bc), from its code: the name packed into words
   after the header's encoded words (encoded_word_count; the words between the header's
   count and that count zeroed): flag 0x8000 set, a word with the packed words' number
   ((length + high bytes + 3) / 4), then per word a plain byte led group (the byte in bits
   24..31 and up to three more) or, for a byte with its high bit, 0x40000000 with that byte
   and up to two more; trailing zero words dropped from the count; 0 when it would pass 64
   words.  So a name is a preimage when packed so it gives those words: each group's reading
   is told by the name's own byte (high bit or not), the bytes past the length zero (the
   name's length and the count before are any the words allow: inv_add_encoded_name_words:
   1 when the name, its length and the count before are one, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_add_encoded_name_words(const unsigned char *header, const unsigned int *words, int value, const unsigned char *name, int length, int count_before,
                               const InvDriverCall *calls, int count)
{
  int high = 0, at, k, total, pos, packed;
  if ( count != 1 || calls[0].kind != INV_DRIVER_ENCODED_COUNT || calls[0].a != (unsigned int)header || calls[0].b != (unsigned int)words )
    return 0;
  for ( k = 0; k < length; k += (signed char)name[k] >= 0 ? 4 : 3 )
    high += (signed char)name[k] < 0;
  packed = (length + high + 3) >> 2;
  if ( (int)calls[0].value + packed + 1 > 64 )
    return value == 0 && header[2] == count_before;
  if ( value != 1 || !(header[11] & 0x80) )
    return 0;
  at = count_before > (int)calls[0].value ? count_before : (int)calls[0].value;
  for ( k = count_before; k < (int)calls[0].value; ++k )
    if ( words[k] )
      return 0;
  if ( (int)words[at] != packed )
    return 0;
  for ( pos = 0, k = 0; k < packed; ++k )   /* (each group by the name's own leading byte) */
  {
    unsigned int want, shift;
    if ( (signed char)name[pos] >= 0 )
      want = (unsigned int)name[pos++] << 24;
    else
      want = 0x40000000;
    for ( shift = 16; pos < length && (int)shift >= 0; shift -= 8 )
      want |= (unsigned int)name[pos++] << shift;
    if ( words[at + 1 + k] != want )
      return 0;
  }
  for ( total = at + 1 + packed; total && !words[total - 1]; --total )
    ;
  return header[2] == total && pos >= length;
}
