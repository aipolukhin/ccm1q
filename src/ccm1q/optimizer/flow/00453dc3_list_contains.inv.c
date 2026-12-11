/* Inverse of list_contains (00453dc3), from its code: whether the record is on the list
   at the other's +0x88 (by word 0).  So the value is read by the same walk
   (inv_list_contains_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_list_contains_holds(const void *record, const unsigned int *owner, int value)
{
  const unsigned int *at;
  for ( at = (const unsigned int *)owner[34]; at; at = (const unsigned int *)at[0] )
    if ( at == record )
      return value == 1;
  return value == 0;
}
