#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern unsigned int membership_count;
extern char str_get_variable_handle[];
SdsEventHandleRecord *get_variable_handle(unsigned int event_index)
{
    if (event_index >= membership_count) {
        report_internal_error(str_get_variable_handle);
        return NULL;
    }
    return get_handle(&variable_handle_chunks, event_index);
}
