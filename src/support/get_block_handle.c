#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern unsigned int block_ordinal_count;
extern char str_bad_block_index[];
SdsEventHandleRecord *get_block_handle(unsigned int event_index)
{
    if (event_index >= block_ordinal_count) {
        report_internal_error(str_bad_block_index);
        return NULL;
    }
    return get_handle(&block_handle_chunks, event_index);
}
