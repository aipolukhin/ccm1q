/* 004968b7. Note an interruption, unwind console modes, then call the
 * previous break hook. The installed poll callback discards EAX. */
#include "ccm1q_raw.h"
typedef void (__cdecl *ConsoleBreakHook)(int);
extern ConsoleBreakHook previous_console_hook __asm__("DAT_004bc200");
extern char console_hook_active __asm__("DAT_004b6068");
extern char console_interrupted __asm__("DAT_004bc1e0");
extern void pop_console_input_state(void) __asm__("FUN_00496770");
extern void __noreturn lib_exit(int) __asm__("FUN_004977b0");
void handle_console_break(int signal_number) __asm__("FUN_004968b7");

void handle_console_break(int signal_number)
{
    int was_active = console_hook_active;
    console_interrupted = 1;
    do
        pop_console_input_state();
    while (console_hook_active);
    if (!was_active)
        return;
    if (!previous_console_hook)
        lib_exit(1);
    if (previous_console_hook != (ConsoleBreakHook)1)
        previous_console_hook(signal_number);
}
