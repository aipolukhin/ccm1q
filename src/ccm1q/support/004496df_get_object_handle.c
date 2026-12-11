/* 004496df resolves an object ordinal through the shared handle-table lookup. */
#include "ccm1q_raw.h"

extern unsigned int object_ordinal_count __asm__("DAT_004bd660");
extern SdsEventHandleChunkCandidate *object_handle_chunks __asm__("DAT_004b8618");
extern char str_get_object_handle[] __asm__("s_get_obj_handle_004a726c");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");
SdsEventHandleRecordCandidate *__cdecl get_object_handle(unsigned int event_index) __asm__("FUN_004496df");

SdsEventHandleRecordCandidate *__cdecl get_object_handle(unsigned int event_index)
{
    if (event_index >= object_ordinal_count) {
        ccm_template_error(str_get_object_handle);
        return NULL;
    }
    return get_handle(&object_handle_chunks, event_index);
}
