/* 00496770. Restore the saved read mode and interrupt hook.
 * Both callers discard EAX. Slots above the third reuse the final slot. */
#include "ccm1q_raw.h"
typedef void (__cdecl *ConsoleBreakHook)(int);
extern ConsoleBreakHook install_poll_hook(ConsoleBreakHook) __asm__("FUN_0048e360");
extern ConsoleBreakHook previous_console_hook __asm__("DAT_004bc200");
extern int console_state_depth __asm__("DAT_004b606c");
extern char console_read_can_fail __asm__("DAT_004bc1e4");
extern char console_hook_active __asm__("DAT_004b6068");
extern int saved_console_read_modes[6] __asm__("DAT_004bc1e8");
extern char saved_console_hook_flags[24] __asm__("DAT_004bc1ec");
void pop_console_input_state(void) __asm__("FUN_00496770");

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
