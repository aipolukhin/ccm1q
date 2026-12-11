/* Inverse of set_derivation (004858ba), from its code: with an index not negative entry
   `entry` past it := {kind, payload} (value the payload); with a negative index entry 0
   sets the index to -kind (value -kind), another entry is table[entry - 1].  So from the
   header after: bit 0 of the ways, the table entry holds them (index not negative, or
   negative and entry not 0); bit 1, the inline kind is -index (entry 0, the index before
   negative, any payload) — both possible for entry 0 when the index after is not
   negative (a kind not above 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_derivation(const InvType *header, int entry, int *table_kind, int *table_payload, int *inline_kind)
{
  int index = header->derivation_index, ways = 0;
  const int *words;
  if ( index >= 0 || entry )
  {
    words = (const int *)((const char *)header->derivation_table + (index >= 0 ? 8 * entry + 8 * index : 8 * entry - 8));
    *table_kind = words[0], *table_payload = words[1];
    ways |= 1;
  }
  if ( !entry )
    *inline_kind = -index, ways |= 2;
  return ways;
}
