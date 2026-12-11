/* Inverse of free_bitmap (00411636), from its code: vfree of the bitmap in its space
   (DAT_004a2b4c).  So the block back: inv_vfree of the space (the freed addresses). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *bitmap_space_free __asm__("DAT_004a2b4c");

int inv_free_bitmap(unsigned int *addresses)
{
  return inv_vfree(bitmap_space_free, addresses);
}
