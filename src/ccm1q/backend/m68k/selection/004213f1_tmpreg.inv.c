/* Inverse of tmpreg (004213f1), from its code: the rule's register (+6) mask; a busy one
   (ccm_busy_register_mask) with busy-special allowed and the rule's +7 set gives 1 and no
   change; another busy one sets conflict_register_mask to it and walks the temporaries with
   ccm_spill_if_conflicting (still busy: the "tmpreg" internal error, which exits: -1); the
   mask then goes into the busy and the scratch masks, the value 0.  So the masks after and
   the trace (the walk's pre-order record: the busy and the scratch masks at its entry and
   exit) give the masks before (inv_tmpreg_member: 1, the busy mask before and the scratch
   masks before as a base and its free bits; 0 none; conflict_register_mask before is
   overwritten: any). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_tmpreg[24] __asm__("DAT_004bc490");
extern void __cdecl ccm_spill_if_conflicting_tmpreg(void *node, int mode) __asm__("FUN_004211fb");
int inv_tmpreg_member(const unsigned char *record, int allow_busy_special, int value, unsigned int busy_after, unsigned int scratch_after,
                      const InvDriverCall *calls, int count, InvTmpregBefore *before)
{
  unsigned int mask;
  if ( record[6] >= 24 )
    return 0;
  mask = register_masks_tmpreg[record[6]];
  if ( value == 1 )
  {
    before->busy = busy_after, before->scratch_base = scratch_after, before->scratch_free = 0;
    return count == 0 && allow_busy_special && record[7] && (busy_after & mask);
  }
  if ( value || (busy_after & mask) != mask || (scratch_after & mask) != mask )
    return 0;
  if ( !count )
  {
    before->busy = busy_after & ~mask, before->scratch_base = scratch_after & ~mask, before->scratch_free = mask;
    return 1;
  }
  if ( count != 1 || calls[0].kind != INV_DRIVER_WALK_TEMPS || calls[0].b != (unsigned int)ccm_spill_if_conflicting_tmpreg || calls[0].c
       || !(calls[0].d & mask) || (allow_busy_special && record[7]) )
    return 0;
  if ( calls[0].out & mask )
    return -1;
  before->busy = calls[0].d, before->scratch_base = calls[0].e, before->scratch_free = 0;
  return busy_after == (calls[0].out | mask) && scratch_after == (calls[0].value | mask);
}
