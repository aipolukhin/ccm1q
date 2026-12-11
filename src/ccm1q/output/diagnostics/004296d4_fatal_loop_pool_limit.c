/* 004296d4 fatal_loop_pool_limit (READ: IDA. Virtual-pool limit handler installed by 00429456. Reports “too many loops” through 004916b0 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl report_fatal_error(char *message) __asm__("FUN_004916b0");
void __cdecl fatal_loop_pool_limit(void) __asm__("FUN_004296d4");

void __cdecl fatal_loop_pool_limit(void)
{
    report_fatal_error("too many loops");
}
