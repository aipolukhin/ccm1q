#include "compiler_abi.h"

int cxx_current_scope_mark(void)
{
    /* The unresolved goto record receives this scope mark at offset 8. */
    return 0;
}
