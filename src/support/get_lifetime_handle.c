#include "compiler_abi.h"

extern unsigned int lifetime_ordinal_count;
extern char str_get_lifetime_handle[];
char ccm_template_error(char *message);
SdsEventHandleRecord *get_lifetime_handle(unsigned int event_index)
{
    if (event_index >= lifetime_ordinal_count) {
        ccm_template_error(str_get_lifetime_handle);
        return NULL;
    }
    return get_handle(&lifetime_handle_chunks, event_index);
}
