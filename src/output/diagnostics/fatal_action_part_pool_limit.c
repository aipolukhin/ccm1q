#include "compiler_abi.h"

extern char report_fatal_error(char *message);
void fatal_action_part_pool_limit(void)
{
    report_fatal_error("too many action parts");
}
