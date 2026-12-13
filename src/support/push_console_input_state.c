/* Save input behavior and optionally install the console break
 * hook. Both callers discard the return register. */
#include "compiler_abi.h"
typedef void (__cdecl *ConsoleBreakHook)(int);
extern ConsoleBreakHook install_poll_hook(ConsoleBreakHook);
extern void handle_console_break(int);
extern ConsoleBreakHook previous_console_hook;
extern int console_state_depth;
extern char console_read_can_fail;
extern char console_hook_active;
extern int saved_console_read_modes[6];
extern char saved_console_hook_flags[24];
extern char console_backspace_key;
extern char console_escape_key;
extern char console_cancel_key;
void push_console_input_state(char allow_failure, int install_hook);

void push_console_input_state(char allow_failure, int install_hook)
{
    int slot = console_state_depth < 3 ? console_state_depth : 2;
    saved_console_read_modes[2 * slot] = console_read_can_fail;
    console_read_can_fail = allow_failure;
    saved_console_hook_flags[8 * slot] = console_hook_active;
    ++console_state_depth;
    if (install_hook && !console_hook_active) {
        previous_console_hook = install_poll_hook(handle_console_break);
        console_hook_active = 1;
    }
    console_backspace_key = 8;
    console_escape_key = 27;
    console_cancel_key = 25;
}
