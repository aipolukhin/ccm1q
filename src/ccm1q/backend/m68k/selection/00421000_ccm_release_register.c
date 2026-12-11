/* 00421000 ccm_release_register (READ: crunch spec) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
unsigned int __cdecl ccm_release_register(int released_register) __asm__("FUN_00421000");

unsigned int __cdecl ccm_release_register(int released_register)
{
  unsigned int kept_mask; // eax

  kept_mask = ~register_masks[released_register];
  ccm_busy_register_mask &= kept_mask;
  return kept_mask;
}
