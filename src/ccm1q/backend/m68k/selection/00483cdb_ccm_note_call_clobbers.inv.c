/* Inverse of ccm_note_call_clobbers (00483cdb), from its code: backend_invalidate_register_mask
   of the scratch registers.  So its inverse: the removals undone (their count, apply). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int scratch_registers_clobbers __asm__("DAT_004bc780");

int inv_ccm_note_call_clobbers(void)
{
  return inv_backend_invalidate_register_mask(scratch_registers_clobbers);
}
