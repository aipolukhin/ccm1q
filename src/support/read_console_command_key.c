/* Turn a two-byte extended key into 256 + scan code.
 * Ctrl-C goes to the compiler's interrupt hook before another read. */
#include "compiler_abi.h"
extern char console_read_can_fail;
extern char console_interrupted;
extern char console_extended_key_pending;
extern int poll_break_counter;
extern int poll_break(void);
extern int read_console_input_byte(void);
extern void push_console_input_state(char, int);
extern void rt_raise_console_interrupt(void);
int read_console_command_key(void);

int read_console_command_key(void)
{
    console_interrupted = 0;
    int key;
    do {
        key = read_console_input_byte();
        if (key < 0)
            continue;
        if (console_extended_key_pending) {
            console_extended_key_pending = 0;
            key += 256;
        } else if (key == 0) {
            console_extended_key_pending = 1;
            key = -1;
        } else if (key == 3) {
            key = -1;
            rt_raise_console_interrupt();
            ++poll_break_counter;
            poll_break();
        }
    } while (key == -1 && !console_read_can_fail && !console_interrupted);
    if (console_interrupted)
        push_console_input_state(0, 1);
    return key;
}
