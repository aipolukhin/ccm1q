/* Inverse of item_tree (004452d4), from its code: the item's action (+0x10): kind 0 none;
   1..3 its payload (+0x18); 23 the item's block (+0x0c) payload (+0x30) when its end kind
   is 3..5 or 7; else none.  So the value is read by the same rule
   (inv_item_tree_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_item_tree_holds(const unsigned int *item, unsigned int value)
{
  const unsigned char *action = (const unsigned char *)item[4], *block = (const unsigned char *)item[3];
  unsigned int got = 0;
  if ( action[21] && action[21] <= 3 )
    got = *(const unsigned int *)(action + 24);
  else if ( action[21] == 23 && block[36] >= 3 && (block[36] <= 5 || block[36] == 7) )
    got = *(const unsigned int *)(block + 48);
  return got == value;
}
