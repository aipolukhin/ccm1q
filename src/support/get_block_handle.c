#include "compiler_abi.h"

extern unsigned int block_ordinal_count;
extern char str_bad_block_index[];
char ccm_template_error(char *message);
SdsEventHandleRecord *get_block_handle(unsigned int event_index)
{
    if (event_index >= block_ordinal_count) {
        ccm_template_error(str_bad_block_index);
        return NULL;
    }
    return get_handle(&block_handle_chunks, event_index);
}
