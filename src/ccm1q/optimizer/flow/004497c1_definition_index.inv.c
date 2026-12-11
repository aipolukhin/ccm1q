/* Inverse of definition_index (004497c1), from its code: a record's index (+4) when set (not -1);
   else the record appended to the list DAT_004b85e8 (append_index_entry) and the count (DAT_004bd644)
   the value, one more after (the template error past 0xfffffffd).  So the value gives, by
   ways: (1) the word the value, nothing changed; (2) the word -1, the list's last entry the
   record (its ways in *list_ways), the count before the value.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int list_definition_index[2] __asm__("DAT_004b85e8");
extern unsigned int count_definition_index __asm__("DAT_004bd644");

int inv_definition_index(const unsigned int *record, unsigned int value, int *list_ways)
{
  const unsigned char *predecessor;
  *list_ways = 0;
  if ( record[1] != 0xffffffffu )
    return record[1] == value;
  return count_definition_index == value + 1 && (*list_ways = inv_append_index_entry(list_definition_index, (unsigned int)record, &predecessor)) ? 2 : 0;
}
