/* Inverse of relation_covers (004563aa), from its code: against the current record
   (DAT_004b86a8): its head block (+0x0c) when flagged 2 (+0x18) and each member of its
   chunks (+0x10: a signed count +4, the members from +8, their flags from +0x68) flagged 2
   in relation with the block (block_in_relation).  So the value is read by the same tests
   (inv_relation_covers_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *current_record_covers __asm__("DAT_004b86a8");

int inv_relation_covers_holds(const unsigned int *block, int value)
{
  const unsigned int *chunk;
  int j;
  if ( (current_record_covers[24] & 2) && inv_block_in_relation_holds(block, *(const unsigned int *const *)(current_record_covers + 12), 1) != 1 )
    return value == 0;
  for ( chunk = *(const unsigned int *const *)(current_record_covers + 16); chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( (((const unsigned char *)chunk)[104 + j] & 2) && inv_block_in_relation_holds(block, (const unsigned int *)chunk[2 + j], 1) != 1 )
        return value == 0;
  return value == 1;
}
