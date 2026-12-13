/* Note an interruption, unwind console modes, then call the
 * previous break hook. The installed poll callback discards EAX. */
#include "compiler_abi.h"
typedef void (__cdecl *ConsoleBreakHook)(int);
extern ConsoleBreakHook previous_console_hook;
extern char console_hook_active;
extern char console_interrupted;
extern void pop_console_input_state(void);
extern void __noreturn lib_exit(int);
void handle_console_break(int signal_number);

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
