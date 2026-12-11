/* Inverse of add_member_listed (00453bd1), from its code: a block without the flag 0x400 (+4)
   added as a member (add_member_marked) and pushed on the list DAT_004b8678 (its +0x84 the
   head before); the value the block.  So the block gives, by ways: (1) flagged before,
   nothing changed; (2) added: the list's head, its +0x84 the head before, the last member of
   the record's chunks.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *listed_blocks_inverse __asm__("DAT_004b8678");

int inv_add_member_listed(const unsigned int *record, const unsigned int *block, unsigned char flag)
{
  const unsigned int *chunk;
  int ways = (block[1] & 0x400) ? 1 : 0;
  if ( !ways || listed_blocks_inverse != block )
    return ways;
  for ( chunk = (const unsigned int *)record[4]; chunk; chunk = (const unsigned int *)chunk[0] )
    if ( inv_add_member_marked(record, chunk, block, flag) )
      return ways | 2;
  return ways;
}
