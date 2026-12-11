/* Inverse of take_and_add_member (00453fff), from its code: the block's list (+0x88) popped
   when it starts with the node; a block without the flag 0x400 (+4) added as a member
   (add_member_marked: the flag then set; the value the chunk), else the value the block.
   So the value gives, by ways: (1) the block: flagged before, no member added; (2) a chunk:
   unflagged before, add_member_marked's ways; the list before: the node popped (its next
   the head now) or as it is (*popped_too: both possible).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_take_and_add_member(const unsigned int *record, const unsigned int *block, unsigned char flag, const unsigned int *node, const void *value, int *popped_too)
{
  *popped_too = (const unsigned int *)block[34] == (const unsigned int *)node[0];
  if ( value == block )
    return (block[1] & 0x400) ? 1 : 0;
  return inv_add_member_marked(record, (const unsigned int *)value, block, flag) ? 2 : 0;
}
