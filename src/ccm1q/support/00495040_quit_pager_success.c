/* 00495040. Default handler for quitting an interactive listing. */
#include "ccm1q_raw.h"
extern void __noreturn fatal_exit(int) __asm__("FUN_00417fbb");
void __noreturn quit_pager_success(void) __asm__("FUN_00495040");

void __noreturn quit_pager_success(void)
{
    fatal_exit(0);
}
