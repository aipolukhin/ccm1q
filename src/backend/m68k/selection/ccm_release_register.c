#include "compiler_abi.h"
#include "m68k_selection.h"

extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
unsigned int ccm_release_register(int released_register)
{
  unsigned int kept_mask;

  kept_mask = ~register_masks[released_register];
  ccm_busy_register_mask &= kept_mask;
  return kept_mask;
}
