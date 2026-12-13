/* Reinstall the handler and queue the signal for poll_break.
 * Interactive callers can ask to run the pending hook immediately. */
#include "compiler_abi.h"
extern _crt_signal_t lib_signal(int, _crt_signal_t);
extern int poll_hook_pending;
extern int poll_hook_argument;
extern char poll_hook_immediate;
extern int poll_break_counter;
extern int poll_break(void);
void record_break_signal(int signal_number);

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
