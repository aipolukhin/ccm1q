/* 004498f8 resolves a lifetime ordinal through the shared handle-table lookup. */
#include "ccm1q_raw.h"

extern unsigned int lifetime_ordinal_count __asm__("DAT_004bd654");
extern SdsEventHandleChunkCandidate *lifetime_handle_chunks __asm__("DAT_004b85f8");
extern char str_get_lifetime_handle[] __asm__("s_get_life_handle_004a72dc");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");
SdsEventHandleRecordCandidate *__cdecl get_lifetime_handle(unsigned int event_index) __asm__("FUN_004498f8");

SdsEventHandleRecordCandidate *__cdecl get_lifetime_handle(unsigned int event_index)
{
    if (event_index >= lifetime_ordinal_count) {
        ccm_template_error(str_get_lifetime_handle);
        return NULL;
    }
    return get_handle(&lifetime_handle_chunks, event_index);
}
