/* Inverse of new_group_binding (00404253), from its code: a binding (allocate_binding: its
   redirect 0, its ordinal -1) with no owner (+0x18), its ordinal the next lifetime number
   (lifetime_ordinal: the binding appended to the lifetime list DAT_004b85f8, the count one
   more), its counts, score, surplus +0x4c, flags, kind and tie 0.  So the binding gives the
   state before: the lifetime count its ordinal (the list's last entry the binding: the
   list's ways in *list_ways, inv_append_index_entry).  1, or 0 when the binding is not
   such. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int lifetime_list_group[2] __asm__("DAT_004b85f8");
extern unsigned int lifetime_count_group __asm__("DAT_004bd654");

int inv_new_group_binding(const unsigned int *binding, int *list_ways)
{
  const unsigned char *predecessor;
  *list_ways = 0;
  if ( binding[6] || binding[8] || binding[14] || binding[15] || binding[18] || binding[19] || binding[12] & 0xffff || binding[10] )
    return 0;
  return lifetime_count_group == binding[9] + 1 && (*list_ways = inv_append_index_entry(lifetime_list_group, (unsigned int)binding, &predecessor)) != 0;
}
