#include "driver_diagnostics.h"
#include "driver_lifecycle.h"

_Noreturn void __cdecl fatal_exit(int count_error)
{
    if (count_error) {
        ++error_count;
    }
    compiler_exit(0);
}
