#include "compiler_abi.h"

extern unsigned int owner_ordinal_count;
extern char str_get_object_handle[];
char ccm_template_error(char *message);
SdsEventHandleRecord *get_object_handle(unsigned int event_index)
{
    if (event_index >= owner_ordinal_count) {
        ccm_template_error(str_get_object_handle);
        return NULL;
    }
    return get_handle(&object_handle_chunks, event_index);
}
