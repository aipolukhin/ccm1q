/* Inverse of close_with_labelled_jump (00408d37), from its code: the block recorded
   (ccm1q_record_existing); under opt_32 without opt_34 a new 8-byte cell (the pool's) in the
   block's +0x2c with no next and the label given, the value the label; else the value
   opt_32's (0) or opt_34's.  So the trace is the one record of the block and the cell (when
   so) holds the label (inv_close_with_labelled_jump_member: 1 and the label in *label (0
   none) when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char opt_32_close __asm__("DAT_004be672");
extern signed char opt_34_close __asm__("DAT_004be674");
int inv_close_with_labelled_jump_member(const unsigned char *block, int value, const InvDriverCall *calls, int count, int *label)
{
  const int *cell;
  if ( count != 1 || calls[0].kind != INV_DRIVER_RECORD_EXISTING || calls[0].a != (unsigned int)block )
    return 0;
  *label = 0;
  if ( !opt_32_close || opt_34_close )
    return value == (opt_32_close ? opt_34_close : 0);
  cell = *(const int *const *)(block + 44);
  if ( !cell || cell[0] || cell[1] != value )
    return 0;
  *label = value;
  return 1;
}
