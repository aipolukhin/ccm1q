/* Inverse of derivation_entry_count (00487afe), from its code: the derivation count, one
   less when there are derivations and the index is negative (an inline first one), plus
   one for the kinds 9..12.  For a kind and an index sign the counts are: index not
   negative: entries - aggregate; negative: 0 (when entries is the aggregate bit) and
   entries + 1 - aggregate (when at least 1); each a byte. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_derivation_entry_count(int entries, int kind_qualifiers, int index_negative, int counts[2])
{
  int kind = kind_qualifiers & 15, is_aggregate = kind >= 9 && kind <= 12, n = 0, count;
  if ( !index_negative )
  {
    count = entries - is_aggregate;
    if ( count >= 0 && count <= 255 )
      counts[n++] = count;
    return n;
  }
  if ( entries == is_aggregate )
    counts[n++] = 0;
  count = entries + 1 - is_aggregate;
  if ( count >= 1 && count <= 255 )
    counts[n++] = count;
  return n;
}
