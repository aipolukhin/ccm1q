/* Report the CRT allocation error when a required allocation fails. */
#include "compiler_abi.h"
#include "memory_options.h"
#include "driver_diagnostics.h"

void *checked_malloc(size_t size);
void *malloc_or_fatal(unsigned int size)
{
    void *allocation = checked_malloc(size);
    if (!allocation)
        report_stream_failure();
    return allocation;
}
