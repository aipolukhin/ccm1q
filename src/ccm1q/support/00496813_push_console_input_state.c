/* 00496813. Save input behavior and optionally install the console break
 * hook. Both callers discard the return register. */
#include "ccm1q_raw.h"
typedef void (__cdecl *ConsoleBreakHook)(int);
extern ConsoleBreakHook install_poll_hook(ConsoleBreakHook) __asm__("FUN_0048e360");
extern void handle_console_break(int) __asm__("FUN_004968b7");
extern ConsoleBreakHook previous_console_hook __asm__("DAT_004bc200");
extern int console_state_depth __asm__("DAT_004b606c");
extern char console_read_can_fail __asm__("DAT_004bc1e4");
extern char console_hook_active __asm__("DAT_004b6068");
extern int saved_console_read_modes[6] __asm__("DAT_004bc1e8");
extern char saved_console_hook_flags[24] __asm__("DAT_004bc1ec");
extern char console_backspace_key __asm__("DAT_004be88a");
extern char console_escape_key __asm__("DAT_004be888");
extern char console_cancel_key __asm__("DAT_004be889");
void push_console_input_state(char allow_failure, int install_hook) __asm__("FUN_00496813");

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
