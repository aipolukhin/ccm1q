#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern unsigned int lifetime_ordinal_count;
extern char str_get_lifetime_handle[];
SdsEventHandleRecord *get_lifetime_handle(unsigned int event_index)
{
    if (event_index >= lifetime_ordinal_count) {
        report_internal_error(str_get_lifetime_handle);
        return NULL;
    }
    return get_handle(&lifetime_handle_chunks, event_index);
}
