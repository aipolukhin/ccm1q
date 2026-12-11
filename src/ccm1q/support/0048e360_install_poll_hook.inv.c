/* Inverse of install_poll_hook (0048e360), from its code: the signals of signal_list (ended
   by 0; -1 skipped) given the hook's handler (the hook itself for 0 and 1, else 0048e4a5)
   by the C library's signal, one ignored before (1) with the restore flag set marked -1 and
   left ignored; then poll_hook the hook, poll_hook_pending and the restore flag 0; the
   value the signal 2's previous handler (none for an ignored one, the old hook for
   0048e4a5).  So the hook given is poll_hook now (inv_install_poll_hook_holds: 1 when the
   state after is the call's for that hook, 0 not; the handlers before are the library's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *poll_hook_install __asm__("DAT_004bb90c");
extern int poll_hook_pending_install __asm__("DAT_004bb904");
extern char signal_restore_install __asm__("DAT_004b52b0");
int inv_install_poll_hook_holds(const void *hook)
{
  return poll_hook_install == hook && !poll_hook_pending_install && !signal_restore_install;
}
