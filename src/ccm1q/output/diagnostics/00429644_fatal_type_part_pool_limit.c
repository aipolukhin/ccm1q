/* 00429644 fatal_type_part_pool_limit (READ: IDA. Virtual-pool limit handler installed by 00429456. Reports “too many type parts” through 004916b0 and exits.) */
#include "ccm1q_raw.h"

extern char __cdecl report_fatal_error(char *message) __asm__("FUN_004916b0");
void __cdecl fatal_type_part_pool_limit(void) __asm__("FUN_00429644");

void __cdecl fatal_type_part_pool_limit(void)
{
    report_fatal_error("too many type parts");
}
