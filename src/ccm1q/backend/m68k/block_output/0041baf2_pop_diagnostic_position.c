/* 0041baf2 pop_diagnostic_position (READ: puts DAT_004b73e0 back into the position push_diagnostic_position replaced) */
#include "ccm1q_raw.h"
extern int diagnostic_position_alternate __asm__("DAT_004bdcb0");
extern int saved_diagnostic_position __asm__("DAT_004b73e0");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char position_saved __asm__("DAT_004be4d2");
int pop_diagnostic_position() __asm__("FUN_0041baf2");

int pop_diagnostic_position()
{
  if ( position_saved )
    diagnostic_position_alternate = saved_diagnostic_position;
  else
    diagnostic_position = saved_diagnostic_position;
  return saved_diagnostic_position;
}
