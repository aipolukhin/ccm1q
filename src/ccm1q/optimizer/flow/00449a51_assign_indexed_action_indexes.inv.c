/* Inverse of assign_indexed_action_indexes (00449a51), from its code: along the blocks
   (by word 0) each action of a block's list (+0x18, by +4) gets its event
   (action_event_index: kept, or the next with the action appended to the handle table
   DAT_004b8608).  So every action after holds an event whose table entry is it; before,
   that event or -1 (those appended: the table's last ones).  1 when every action is its
   event's entry. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *action_handles_indexed __asm__("DAT_004b8608");

int inv_assign_indexed_action_indexes(const unsigned int *first_block)
{
  static const unsigned char *chunks[65536];
  const unsigned char *chunk;
  const unsigned int *block, *action;
  int count = 0;
  /* (the table's chunks in an array: an event's entry by its chunk index) */
  for ( chunk = action_handles_indexed; chunk; chunk = *(const unsigned char *const *)chunk )
    if ( count == 65536 )
      return -1;
    else
      chunks[count++] = chunk;
  for ( block = first_block; block; block = (const unsigned int *)block[0] )
    for ( action = (const unsigned int *)block[6]; action; action = (const unsigned int *)action[1] )
    {
      unsigned int event = action[6], k = event / 62;
      if ( (int)k >= count || *(const unsigned short *)(chunks[k] + 4) <= event % 62 || ((const unsigned int *const *)(chunks[k] + 8))[event % 62] != action )
        return 0;
    }
  return 1;
}
