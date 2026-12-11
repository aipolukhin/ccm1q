/* 004078d0 clear_globals_70b8 (READ: DAT_004b70b8, DAT_004b70bc 0) */
#include "ccm1q_raw.h"
extern int last_action_kind __asm__("DAT_004b70b8");
extern int last_listing_line_number __asm__("DAT_004b70bc");
void clear_globals_70b8() __asm__("FUN_004078d0");

void clear_globals_70b8()
{
  last_action_kind = 0;
  last_listing_line_number = 0;
}
