/* Inverse of uses_covered (004566d4), from its code: 1 for a record without +4 whose
   block ends with kind 7; else for each use of its list (+0x1c) without +0x0c, with an
   owner, not flagged (+0x21), each of the owner's unfreed definitions (+0x50) whose block
   (+0x0c) is on the current record's list (DAT_004b86a8, list_contains) and whose event is
   in the record's bitmap (+0x20, bv_test) must have its target (+0x10) on the chain
   DAT_004b86b0 (by +0x40): else 0.  So the value is read by the same tests
   (inv_uses_covered_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_record_covered __asm__("DAT_004b86a8");
extern unsigned int *target_chain_covered __asm__("DAT_004b86b0");

int inv_uses_covered_holds(const unsigned int *record, int value)
{
  const unsigned int *use, *definition, *k;
  if ( !record[1] && ((const unsigned char *)record[3])[36] == 7 )
    return value == 1;
  for ( use = (const unsigned int *)record[7]; use; use = (const unsigned int *)use[0] )
    if ( !use[3] && use[4] && !((const unsigned char *)use)[33] )
      for ( definition = (const unsigned int *)((const unsigned int *)use[4])[20]; definition; definition = (const unsigned int *)definition[0] )
        if ( !((const unsigned char *)definition)[20] && inv_list_contains_holds(current_record_covered, (const unsigned int *)definition[3], 1) == 1
             && inv_bv_test_holds((const unsigned int *)record[8], definition[1], 1) == 1 )
        {
          for ( k = target_chain_covered; k && definition[4] != (unsigned int)k; k = (const unsigned int *)k[16] )
            ;
          if ( !k )
            return value == 0;
        }
  return value == 1;
}
