/* Invalidate tracked scratch registers across a call. */
#include "compiler_abi.h"
extern void __cdecl backend_invalidate_register_mask(unsigned int mask);
extern unsigned int scratch_registers;
int ccm_note_call_clobbers(void);

int ccm_note_call_clobbers(void)
{
  backend_invalidate_register_mask(scratch_registers);
  return 0;
}
