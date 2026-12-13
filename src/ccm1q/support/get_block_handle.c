#include "compiler_abi.h"

extern unsigned int block_ordinal_count;
extern SdsEventHandleChunk *block_handle_chunks;
extern char str_bad_block_index[];
extern char __cdecl ccm_template_error(char *message);
extern SdsEventHandleRecord *__cdecl get_handle(SdsEventHandleChunk **table, unsigned int event_index);
SdsEventHandleRecord *__cdecl get_block_handle(unsigned int event_index);

SdsEventHandleRecord *__cdecl get_block_handle(unsigned int event_index)
{
    if (event_index >= block_ordinal_count) {
        ccm_template_error(str_bad_block_index);
        return NULL;
    }
    return get_handle(&block_handle_chunks, event_index);
}
