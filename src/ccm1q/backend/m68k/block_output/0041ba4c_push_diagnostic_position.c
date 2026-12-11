/* 0041ba4c push_diagnostic_position (READ: saves the current position (DAT_004bdcac, or DAT_004bdcb0 under DAT_004be4d2) in DAT_004b73e0 and sets it to its argument (an item's line); deadcode_removal and the folds call it around eval_en and warnings) */
#include "ccm1q_raw.h"
extern int diagnostic_position_alternate __asm__("DAT_004bdcb0");
extern int saved_diagnostic_position __asm__("DAT_004b73e0");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char position_saved __asm__("DAT_004be4d2");
int __cdecl push_diagnostic_position(int new_position) __asm__("FUN_0041ba4c");

int __cdecl push_diagnostic_position(int new_position)
{
  int result; // eax

  if ( position_saved )
  {
    result = diagnostic_position_alternate;
    saved_diagnostic_position = diagnostic_position_alternate;
    if ( new_position )
    {
      result = new_position;
      diagnostic_position_alternate = new_position;
    }
  }
  else
  {
    result = diagnostic_position;
    saved_diagnostic_position = diagnostic_position;
    if ( new_position )
    {
      diagnostic_position = new_position;
      return new_position;
    }
  }
  return result;
}
