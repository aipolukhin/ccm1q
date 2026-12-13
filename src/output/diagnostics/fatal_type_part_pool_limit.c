#include "compiler_abi.h"

extern char __cdecl report_fatal_error(char *message);
void __cdecl fatal_type_part_pool_limit(void);

void __cdecl fatal_type_part_pool_limit(void)
{
    report_fatal_error("too many type parts");
}
