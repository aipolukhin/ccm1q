/* Inverse of reset_internal_labels (004057e0), from its code: the internal label counter
   (DAT_004b70b0) set to 1.  So the counter before is lost (any); the one now is 1
   (inv_reset_internal_labels_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int internal_label_counter_reset __asm__("DAT_004b70b0");
int inv_reset_internal_labels_holds(void)
{
  return internal_label_counter_reset == 1;
}
