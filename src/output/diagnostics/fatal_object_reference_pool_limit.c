#include "compiler_abi.h"

extern char __cdecl report_fatal_error(char *message);
void __cdecl fatal_object_reference_pool_limit(void);

void __cdecl fatal_object_reference_pool_limit(void)
{
    report_fatal_error("too many objrefs");
}
