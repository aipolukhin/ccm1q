/* Inverse of is_only_def (00456486), from its code: the record's first live use
   (first_live_use; none: the template error), its owner's (+0x10) definitions: an unfreed
   one of another target whose block is on the current record's list (DAT_004b86a8,
   list_contains) gives 0; else the use's single related index (its chunk +0x1c holding
   one; else the template error) and bit_exclusive of the owner at it against the current
   record's head (+0x0c).  So the value is read by the same tests
   (inv_is_only_def_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_record_only __asm__("DAT_004b86a8");

int inv_is_only_def_holds(const unsigned int *record, int value)
{
  const unsigned int *use, *definition, *chunk;
  for ( use = (const unsigned int *)record[7]; use && (use[3] || !use[4] || !((const unsigned char *)use)[33]); use = (const unsigned int *)use[0] )
    ;
  if ( !use )
    return -1;
  for ( definition = (const unsigned int *)((const unsigned int *)use[4])[20]; definition; definition = (const unsigned int *)definition[0] )
    if ( !((const unsigned char *)definition)[20] && (const unsigned int *)definition[4] != record && inv_list_contains_holds(current_record_only, (const unsigned int *)definition[3], 1) == 1 )
      return value == 0;
  chunk = (const unsigned int *)use[7];
  if ( !chunk || chunk[1] != 1 )
    return -1;
  return inv_bit_exclusive_holds((const unsigned int *)use[4], chunk[2], (const unsigned int *)current_record_only[3], value != 0);
}
