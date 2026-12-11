/* Inverse of common_relation_ancestor (0043a807), from its code: the block of the lower
   relation order (+0x58, signed) walked up its ancestors (+0x4c) to the first in relation
   with the other (block_in_relation); none: the root (DAT_004bd6f0).  So the value is read
   by the same walk (inv_common_relation_ancestor_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *relation_root_ancestor __asm__("DAT_004bd6f0");

int inv_common_relation_ancestor_holds(const unsigned int *first, const unsigned int *second, const unsigned int *value)
{
  if ( (int)second[22] < (int)first[22] )
  {
    const unsigned int *t = first;
    first = second, second = t;
  }
  while ( first && inv_block_in_relation_holds(first, second, 1) != 1 )
    first = (const unsigned int *)first[19];
  return value == (first ? first : relation_root_ancestor);
}
