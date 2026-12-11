/* 0047847b take_pending_mode_flag (READ: the flag DAT_004b9912 given and cleared (00478270 clears it at the start)) */
#include "ccm1q_raw.h"
extern char pending_mode_flag __asm__("DAT_004b9912");
int take_pending_mode_flag() __asm__("FUN_0047847b");

int take_pending_mode_flag()
{
  int pending_flag; // [esp+Ch] [ebp-4h]

  pending_flag = pending_mode_flag;
  pending_mode_flag = 0;
  return pending_flag;
}
