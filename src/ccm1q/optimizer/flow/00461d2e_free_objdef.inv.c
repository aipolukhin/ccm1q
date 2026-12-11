/* Inverse of free_objdef (00461d2e), from its code: the first of the owner's definitions
   (+0x50, by word 0) not freed (+0x14 byte 0) of the event (+4) marked freed (1), the value
   it (none: the template error).  So the value gives the event (its +4) and the mark
   before (0); no earlier one of that event unfreed.  1, or 0 when not so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_free_objdef(const unsigned int *owner, const unsigned int *value, unsigned int *event)
{
  const unsigned int *at;
  *event = value[1];
  if ( ((const unsigned char *)value)[20] != 1 )
    return 0;
  for ( at = (const unsigned int *)owner[20]; at && at != value; at = (const unsigned int *)at[0] )
    if ( !((const unsigned char *)at)[20] && at[1] == value[1] )
      return 0;
  return at == value;
}
