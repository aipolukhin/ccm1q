/* 0041ac68 fatal_definition_pool_limit (READ: IDA. Virtual-pool limit handler installed by 0041ac40. Reports “too many definitions” through 004916b0 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl report_fatal_error(char *message) __asm__("FUN_004916b0");
void __cdecl fatal_definition_pool_limit(void) __asm__("FUN_0041ac68");

void __cdecl fatal_definition_pool_limit(void)
{
    report_fatal_error("too many definitions");
}
