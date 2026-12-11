/* Inverse of action_event_index (004495be), from its code: an action handle's event (+0x18) when set (not -1);
   else the record appended to the list DAT_004b8608 (append_index_entry) and the count (DAT_004bd648)
   the value, one more after (the template error past 0xfffffffd).  So the value gives, by
   ways: (1) the word the value, nothing changed; (2) the word -1, the list's last entry the
   record (its ways in *list_ways), the count before the value.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int list_action_event_index[2] __asm__("DAT_004b8608");
extern unsigned int count_action_event_index __asm__("DAT_004bd648");

int inv_action_event_index(const unsigned int *record, unsigned int value, int *list_ways)
{
  const unsigned char *predecessor;
  *list_ways = 0;
  if ( record[6] != 0xffffffffu )
    return record[6] == value;
  return count_action_event_index == value + 1 && (*list_ways = inv_append_index_entry(list_action_event_index, (unsigned int)record, &predecessor)) ? 2 : 0;
}
