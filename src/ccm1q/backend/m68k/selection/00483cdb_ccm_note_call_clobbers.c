/* 00483cdb. Invalidate tracked scratch registers across a call. */
#include "ccm1q_raw.h"
extern void __cdecl backend_invalidate_register_mask(unsigned int mask) __asm__("FUN_00483cf4");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
int ccm_note_call_clobbers(void) __asm__("FUN_00483cdb");

int ccm_note_call_clobbers(void)
{
  backend_invalidate_register_mask(scratch_registers);
  return 0;
}
