/* Inverse of class_register_free (004341cc), from its code: allocate_rule_register for the
   header's backend type class with registers_taken 0 (taken and frame_size put back
   after).  So a register gives the type classes whose first rule free under the busy mask
   gives it (inv_allocate_rule_register_classes), the header's class among them. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int busy_registers_class_free __asm__("DAT_004bdc48");

unsigned int inv_class_register_free(int register_id)
{
  return inv_allocate_rule_register_classes(register_id, -1, busy_registers_class_free);
}
