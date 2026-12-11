/* Inverse of new_owner_binding (004049fa), from its code: a binding (allocate_binding) of
   the owner (+0x18), its ordinal the next lifetime number (lifetime_ordinal), its counts,
   score, surplus, flags and tie 0, its scales (+0x40, +0x44) the owner's (+0x38, +0x3c),
   its kind (+0x31) the owner's (+0x30), its key (+0x54) the owner's (+0x48), no bitmap.  So
   the binding gives the owner (its +0x18) and the lifetime count before (its ordinal: the
   list's last entry it, *list_ways).  1 when its fields are the owner's so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int lifetime_list_owner_binding[2] __asm__("DAT_004b85f8");
extern unsigned int lifetime_count_owner_binding __asm__("DAT_004bd654");

int inv_new_owner_binding(const unsigned int *binding, const unsigned char **owner, int *list_ways)
{
  const unsigned char *o = (const unsigned char *)binding[6], *predecessor;
  *owner = o, *list_ways = 0;
  if ( !o || binding[14] || binding[15] || binding[18] || binding[19] || ((const unsigned char *)binding)[0x30] || binding[10] || binding[11] || binding[8] )
    return 0;
  if ( binding[16] != *(const unsigned int *)(o + 0x38) || binding[17] != *(const unsigned int *)(o + 0x3c) || ((const unsigned char *)binding)[0x31] != o[0x30]
       || binding[21] != *(const unsigned int *)(o + 0x48) )
    return 0;
  return lifetime_count_owner_binding == binding[9] + 1 && (*list_ways = inv_append_index_entry(lifetime_list_owner_binding, (unsigned int)binding, &predecessor)) != 0;
}
