/* Inverse of lifetime_ordinal (0044988f), from its code: a binding's ordinal (+0x24) when
   set (not -1); else the binding appended to the lifetime list (DAT_004b85f8:
   append_index_entry) and the lifetime count (DAT_004bd654) the value, one more after (the
   template error past 0xfffffffd).  So the value gives, by ways: (1) the ordinal the value,
   nothing changed; (2) the ordinal -1, the list's last entry the binding (its ways in
   *list_ways: inv_append_index_entry), the count before the value.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int lifetime_list_ordinal[2] __asm__("DAT_004b85f8");
extern unsigned int lifetime_count_ordinal __asm__("DAT_004bd654");

int inv_lifetime_ordinal(const unsigned int *binding, unsigned int value, int *list_ways)
{
  const unsigned char *predecessor;
  int ways = 0;
  *list_ways = 0;
  if ( binding[9] != 0xffffffffu )
    return binding[9] == value;
  if ( lifetime_count_ordinal == value + 1 && (*list_ways = inv_append_index_entry(lifetime_list_ordinal, (unsigned int)binding, &predecessor)) )
    ways |= 2;
  return ways;
}
