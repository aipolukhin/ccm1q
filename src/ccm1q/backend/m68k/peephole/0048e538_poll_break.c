/* 0048e538 poll_break (READ: keyboard break check every 5 lines) */
#include "ccm1q_raw.h"
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int console_key_hit(void) __asm__("FID_conflict:__kbhit");
extern int poll_hook_pending __asm__("DAT_004bb904");
extern void (__cdecl *poll_hook)(int) __asm__("DAT_004bb90c");
extern int poll_hook_argument __asm__("DAT_004bb900");
int poll_break() __asm__("FUN_0048e538");

int poll_break()
{
  poll_break_counter = 0;
  console_key_hit();
  if ( poll_hook_pending && poll_hook )
  {
    poll_hook_pending = 0;
    poll_hook(poll_hook_argument);
  }
  return 1;
}
