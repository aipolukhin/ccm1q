/* Inverse of mark_items_one (0045635e), from its code: along the items (+0x18, by +4)
   each one's state byte (+0x48) not 3 set 1.  So the items after hold 1 or 3: a 3 was 3,
   a 1 any but 3 before.  1 when every item holds 1 or 3. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_mark_items_one(const unsigned int *record)
{
  const unsigned char *item;
  for ( item = (const unsigned char *)record[6]; item; item = *(const unsigned char *const *)(item + 4) )
    if ( item[72] != 1 && item[72] != 3 )
      return 0;
  return 1;
}
