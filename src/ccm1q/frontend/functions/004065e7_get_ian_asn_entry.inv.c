/* Inverse of get_ian_asn_entry (004065e7), from its code: the record's index (+0x18) walked
   through the index chunks (DAT_004bd668, by word 0; each holds +4 entries, a halfword) to
   its chunk (none: the template error), the value its 8-byte entry at +120.  The state is
   not changed, so the value is read by the same walk (inv_get_ian_asn_entry_holds: 1 when
   it is the call's, 0 not, -1 past the chunks). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned char *index_chunks_entry __asm__("DAT_004bd668");
int inv_get_ian_asn_entry_holds(const unsigned int *record, unsigned long long value)
{
  const unsigned char *chunk = index_chunks_entry;
  unsigned int index = record[6];
  while ( chunk && *(const unsigned short *)(chunk + 4) <= index )
    index -= *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk;
  if ( !chunk )
    return -1;
  return !memcmp(chunk + 120 + 8 * index, &value, 8);
}
