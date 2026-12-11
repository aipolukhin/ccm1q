/* Inverse of ccm_assign_owner_membership (0044971b), from its code: an owner's membership (+0x20) when set (not -1);
   else the record appended to the list DAT_004b8610 (append_index_entry) and the count (DAT_004bd64c)
   the value, one more after (the template error past 0xfffffffd).  So the value gives, by
   ways: (1) the word the value, nothing changed; (2) the word -1, the list's last entry the
   record (its ways in *list_ways), the count before the value.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int list_ccm_assign_owner_membership[2] __asm__("DAT_004b8610");
extern unsigned int count_ccm_assign_owner_membership __asm__("DAT_004bd64c");

int inv_ccm_assign_owner_membership(const unsigned int *record, unsigned int value, int *list_ways)
{
  const unsigned char *predecessor;
  *list_ways = 0;
  if ( record[8] != 0xffffffffu )
    return record[8] == value;
  return count_ccm_assign_owner_membership == value + 1 && (*list_ways = inv_append_index_entry(list_ccm_assign_owner_membership, (unsigned int)record, &predecessor)) ? 2 : 0;
}
