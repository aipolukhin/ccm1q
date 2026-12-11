/* 0048e4a5. Reinstall the handler and queue the signal for poll_break.
 * Interactive callers can ask to run the pending hook immediately. */
#include "ccm1q_raw.h"
extern _crt_signal_t lib_signal(int, _crt_signal_t) __asm__("_signal");
extern int poll_hook_pending __asm__("DAT_004bb904");
extern int poll_hook_argument __asm__("DAT_004bb900");
extern char poll_hook_immediate __asm__("DAT_004bb908");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int poll_break(void) __asm__("FUN_0048e538");
void record_break_signal(int signal_number) __asm__("FUN_0048e4a5");

void record_break_signal(int signal_number)
{
    lib_signal(signal_number, record_break_signal);
    ++poll_hook_pending;
    poll_hook_argument = signal_number;
    if (poll_hook_immediate) {
        ++poll_break_counter;
        poll_break();
    }
}
