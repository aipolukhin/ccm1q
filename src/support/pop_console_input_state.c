/* Restore the saved read mode and interrupt hook.
 * Both callers discard EAX. Slots above the third reuse the final slot. */
#include "compiler_abi.h"
typedef void (__cdecl *ConsoleBreakHook)(int);
extern ConsoleBreakHook install_poll_hook(ConsoleBreakHook);
extern ConsoleBreakHook previous_console_hook;
extern int console_state_depth;
extern char console_read_can_fail;
extern char console_hook_active;
extern int saved_console_read_modes[6];
extern char saved_console_hook_flags[24];
void pop_console_input_state(void);

void pop_console_input_state(void)
{
    int slot = console_state_depth ? console_state_depth - 1 : 0;
    if (slot >= 3)
        slot = 2;
    console_read_can_fail = saved_console_read_modes[2 * slot];
    if (console_hook_active) {
        console_hook_active = saved_console_hook_flags[8 * slot];
        if (!console_hook_active)
            install_poll_hook(previous_console_hook);
    }
    if (console_state_depth)
        --console_state_depth;
}
