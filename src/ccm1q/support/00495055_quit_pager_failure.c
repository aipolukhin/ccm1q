/* 00495055. Exit handler for terminating the listing with an error. */
#include "ccm1q_raw.h"
extern void __noreturn fatal_exit(int) __asm__("FUN_00417fbb");
void __noreturn quit_pager_failure(void) __asm__("FUN_00495055");

void __noreturn quit_pager_failure(void)
{
    fatal_exit(1);
}
