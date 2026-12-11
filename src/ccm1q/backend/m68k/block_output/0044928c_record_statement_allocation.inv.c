/* Inverse of record_statement_allocation (0044928c), from its code: the pair's low word
   the lesser (signed) of it and the frame size (DAT_004bdc20), its high word ORed with the
   registers taken (DAT_004bdc24); set_ian_asn of the context with the frame size and the
   scratch registers used (DAT_004bdca4) without the committed mask, with the taken ones
   (its value not kept).  So the pair after gives the pair before: the low word it (below
   the frame size) or any not below it (equal: [*low_low, INT_MAX]); the high word with the
   taken registers any (*high_free); the context's entry before by set_ian_asn's ways
   (inv_set_ian_asn for either of its values: the minimum, the index).  The ways of the
   entry (0 when the state is not the call's). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int frame_size_statement __asm__("DAT_004bdc20");
extern unsigned int registers_taken_statement __asm__("DAT_004bdc24");
extern unsigned int scratch_registers_statement __asm__("DAT_004bdca4");
extern unsigned char *index_chunks_statement __asm__("DAT_004bd668");

int inv_record_statement_allocation(long long value, const unsigned int *context, unsigned int committed, int *low_low, int *low_high, unsigned int *high_free,
                                    unsigned int *entry_flags_free)
{
  int low = (int)value;
  unsigned int high = (unsigned int)(value >> 32), index = context[6], flags = (scratch_registers_statement & ~committed) | registers_taken_statement;
  const unsigned char *chunk = index_chunks_statement;
  const int *entry;
  if ( low > frame_size_statement || (high & registers_taken_statement) != registers_taken_statement )
    return 0;
  *low_low = low, *low_high = low < frame_size_statement ? low : 0x7fffffff, *high_free = registers_taken_statement;
  while ( chunk && *(const unsigned short *)(chunk + 4) <= index )
    index -= *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk;
  if ( !chunk )
    return 0;
  entry = (const int *)(chunk + 120 + 8 * index);
  return (inv_set_ian_asn(entry[0], (unsigned int)entry[1], index, frame_size_statement, flags, (unsigned int)frame_size_statement, entry_flags_free) & 1)
         | (inv_set_ian_asn(entry[0], (unsigned int)entry[1], index, frame_size_statement, flags, index, entry_flags_free) & 2);
}
