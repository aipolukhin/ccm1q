#include "compiler_abi.h"
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
unsigned int __cdecl ccm_release_register(int released_register);

unsigned int __cdecl ccm_release_register(int released_register)
{
  unsigned int kept_mask;

  kept_mask = ~register_masks[released_register];
  ccm_busy_register_mask &= kept_mask;
  return kept_mask;
}
