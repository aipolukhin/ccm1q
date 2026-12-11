/* Inverse of first_live_use (00456636), from its code: none for a record without +4 whose
   block (+0x0c) ends with kind 7; else the first use of its list (+0x1c, by word 0)
   without +0x0c, with +0x10 and its byte +0x21.  So the value is read by the same rule
   on the record (inv_first_live_use_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_first_live_use_holds(const unsigned int *record, const unsigned int *value)
{
  const unsigned int *use;
  if ( !record[1] && ((const unsigned char *)record[3])[36] == 7 )
    return !value;
  for ( use = (const unsigned int *)record[7]; use && (use[3] || !use[4] || !((const unsigned char *)use)[33]); use = (const unsigned int *)use[0] )
    ;
  return use == value;
}
