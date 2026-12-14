/* Report the CRT allocation error when a required allocation fails. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

void *checked_malloc(size_t size);
void *malloc_or_fatal(size_t size)
{
    void *allocation = checked_malloc(size);
    if (!allocation)
        report_stream_failure();
    return allocation;
}
