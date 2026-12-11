/* Inverse of ccm_is_temporary_register_node (0042157d), from its code: 1 for a REG node
   (opcode 10) whose register is -1 or one whose mask misses registers_taken.  So 1 has the
   REG nodes of those registers, 0 the other nodes. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int register_masks_temporary[24] __asm__("DAT_004bc490");
extern int registers_taken_temporary __asm__("DAT_004bdc24");

void inv_ccm_is_temporary_register_node(InvValueSet *registers)
{
  int k;
  registers->except = 0, registers->count = 0;
  registers->value[registers->count++] = -1;
  for ( k = 0; k < 24; ++k )
    if ( !(register_masks_temporary[k] & (unsigned int)registers_taken_temporary) )
      registers->value[registers->count++] = k;
}
