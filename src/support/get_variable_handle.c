#include "compiler_abi.h"

extern unsigned int variable_ordinal_count;
extern SdsEventHandleChunk *variable_handle_chunks;
extern char str_get_variable_handle[];
extern char __cdecl ccm_template_error(char *message);
extern SdsEventHandleRecord *__cdecl get_handle(SdsEventHandleChunk **table, unsigned int event_index);
SdsEventHandleRecord *__cdecl get_variable_handle(unsigned int event_index);

SdsEventHandleRecord *__cdecl get_variable_handle(unsigned int event_index)
{
    if (event_index >= variable_ordinal_count) {
        ccm_template_error(str_get_variable_handle);
        return NULL;
    }
    return get_handle(&variable_handle_chunks, event_index);
}
