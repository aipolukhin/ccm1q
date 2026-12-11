/* Inverse of new_item (0040af4d), from its code: an item (allocate_item) with +0x18 -1,
   the block (+0x0c) and the action (+0x10) given, word 0 the diagnostic position
   (DAT_004bdcac).  So the item gives the arguments (its +0x0c, +0x10) and the position;
   1 when its other fields are allocate_item's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_new_item(const unsigned int *item, const void **block, const void **action, unsigned int *position)
{
  *block = (const void *)item[3], *action = (const void *)item[4], *position = item[0];
  return item[6] == 0xffffffffu && !item[7] && !item[16] && !item[17] && !((const unsigned char *)item)[72] && inv_clear_quad_block(item + 8) && inv_clear_quad(item + 12);
}
