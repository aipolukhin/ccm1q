#include "compiler_abi.h"

extern unsigned int object_ordinal_count;
extern SdsEventHandleChunk *object_handle_chunks;
extern char str_get_object_handle[];
extern char __cdecl ccm_template_error(char *message);
extern SdsEventHandleRecord *__cdecl get_handle(SdsEventHandleChunk **table, unsigned int event_index);
SdsEventHandleRecord *__cdecl get_object_handle(unsigned int event_index);

SdsEventHandleRecord *__cdecl get_object_handle(unsigned int event_index)
{
    if (event_index >= object_ordinal_count) {
        ccm_template_error(str_get_object_handle);
        return NULL;
    }
    return get_handle(&object_handle_chunks, event_index);
}
