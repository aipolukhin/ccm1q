/* Inverse of set_mode (00454736), from its code: the current section (DAT_004bd604) set to
   8.  So the section before is lost (any); the one now is 8 (inv_set_mode_holds: 1 when
   so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int current_section_mode __asm__("DAT_004bd604");
int inv_set_mode_holds(void)
{
  return current_section_mode == 8;
}
