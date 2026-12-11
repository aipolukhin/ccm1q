/* 004057e0 reset_internal_labels (READ: the internal label counter DAT_004b70b0 set to 1 (begin_unit)) */
#include "ccm1q_raw.h"
extern int internal_label_counter __asm__("DAT_004b70b0");
void reset_internal_labels() __asm__("FUN_004057e0");

void reset_internal_labels()
{
  internal_label_counter = 1;
}
