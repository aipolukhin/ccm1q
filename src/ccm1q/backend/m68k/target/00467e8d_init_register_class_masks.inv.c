/* Inverse of init_register_class_masks (00467e8d), from its code: register_type_class_masks
   (24 halfwords): the first 8 the low mask (3, or 31 with byte 3 of target_cpu_flags's sign
   bit) with 0x3fe0, the next 8 3, the last 8 0x2c1f; the value the first.  So the masks
   before are lost (any): the masks after hold (inv_init_register_class_masks_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned short register_type_class_masks_init[24] __asm__("DAT_004bc590");
extern signed char target_cpu_flags_3_init __asm__("DAT_004bd3fc+3");
int inv_init_register_class_masks_holds(int value)
{
  unsigned short first = (unsigned short)((target_cpu_flags_3_init >= 0 ? 3 : 31) | 0x3fe0);
  int k;
  for ( k = 0; k < 24; ++k )
    if ( register_type_class_masks_init[k] != (k < 8 ? first : k < 16 ? 3 : 0x2c1f) )
      return 0;
  return value == first;
}
