/* Inverse of take_pending_flag2 (00442cfd), from its code: a record without bit 1 at +6:
   the value the record; else the first of its list (+0x10, by word 0) with bit 2 (+0x14)
   gets it cleared and is the value (none: 0).  So the value gives, by ways: (1) the record
   (its bit clear); (2) a member: its bit 2 set before, none before it with it; (4) 0: none
   of them with it.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_take_pending_flag2(const unsigned int *record, const unsigned int *value)
{
  const unsigned int *at;
  if ( !(((const unsigned char *)record)[6] & 1) )
    return value == record ? 1 : 0;
  for ( at = (const unsigned int *)record[4]; at && at != value; at = (const unsigned int *)at[0] )
    if ( at[5] & 2 )
      return 0;
  if ( !value )
    return 4;
  return at == value && !(value[5] & 2) ? 2 : 0;
}
