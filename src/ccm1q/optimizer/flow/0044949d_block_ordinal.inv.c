/* Inverse of block_ordinal (0044949d), from its code: a block's ordinal (+0x3c) when set (not -1);
   else the record appended to the list DAT_004b85f0 (append_index_entry) and the count (DAT_004bd65c)
   the value, one more after (the template error past 0xfffffffd).  So the value gives, by
   ways: (1) the word the value, nothing changed; (2) the word -1, the list's last entry the
   record (its ways in *list_ways), the count before the value.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int list_block_ordinal[2] __asm__("DAT_004b85f0");
extern unsigned int count_block_ordinal __asm__("DAT_004bd65c");

int inv_block_ordinal(const unsigned int *record, unsigned int value, int *list_ways)
{
  const unsigned char *predecessor;
  *list_ways = 0;
  if ( record[15] != 0xffffffffu )
    return record[15] == value;
  return count_block_ordinal == value + 1 && (*list_ways = inv_append_index_entry(list_block_ordinal, (unsigned int)record, &predecessor)) ? 2 : 0;
}
