/* Inverse of push_worklist_block (00450da9), from its code: the block flagged 0x2000 (+4)
   and linked to the list head (+0x84), the value the block.  So the block gives the head
   before (its +0x84); its flag bit before any.  1 when flagged. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_push_worklist_block(const unsigned int *block, const void **head)
{
  *head = (const void *)block[33];
  return (block[1] & 0x2000) != 0;
}
