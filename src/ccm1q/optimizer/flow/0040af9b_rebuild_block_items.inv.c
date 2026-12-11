/* Inverse of rebuild_block_items (0040af9b), from its code: the block's item list (+0x18
   head, +0x1c tail) emptied and remade along its actions (+0x10, by word 0): an action of
   kind 29 made 20 with no item; each action's item (+0x0c) of the block, appended (+4 next 0,
   +8 previous).  So the list after is the actions' items in order; a kind-20 action without
   an item was 29 (its item any) or 20 before; the items' words before any.  1 when so. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_rebuild_block_items(const unsigned int *block)
{
  const unsigned int *action, *expected = 0, *previous = 0;
  const unsigned int *at = (const unsigned int *)block[6];
  for ( action = (const unsigned int *)block[4]; action; action = (const unsigned int *)action[0] )
  {
    const unsigned int *item = (const unsigned int *)action[3];
    if ( ((const unsigned char *)action)[21] == 29 )
      return 0;
    if ( !item )
      continue;
    if ( item != at || (const unsigned int *)item[3] != block || (const unsigned int *)item[2] != previous )
      return 0;
    previous = item, at = (const unsigned int *)item[1];
  }
  (void)expected;
  return !at && (const unsigned int *)block[7] == previous;
}
