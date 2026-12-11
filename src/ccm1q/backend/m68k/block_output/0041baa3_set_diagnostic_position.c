/* 0041baa3 set_diagnostic_position (READ: the position the argument or the saved one) */
#include "ccm1q_raw.h"
extern int saved_diagnostic_position __asm__("DAT_004b73e0");
extern int diagnostic_position_alternate __asm__("DAT_004bdcb0");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char position_saved __asm__("DAT_004be4d2");
int __cdecl set_diagnostic_position(int position) __asm__("FUN_0041baa3");

int __cdecl set_diagnostic_position(int position)
{
  int new_position; // [esp+Ch] [ebp-4h]

  if ( position )
    new_position = position;
  else
    new_position = saved_diagnostic_position;
  if ( position_saved )
    diagnostic_position_alternate = new_position;
  else
    diagnostic_position = new_position;
  return new_position;
}
