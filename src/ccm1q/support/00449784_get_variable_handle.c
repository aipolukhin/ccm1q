/* 00449784 resolves a variable ordinal through the shared handle-table lookup. */
#include "ccm1q_raw.h"

extern unsigned int variable_ordinal_count __asm__("DAT_004bd64c");
extern SdsEventHandleChunkCandidate *variable_handle_chunks __asm__("DAT_004b8610");
extern char str_get_variable_handle[] __asm__("s_get_var_handle_004a7290");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");
SdsEventHandleRecordCandidate *__cdecl get_variable_handle(unsigned int event_index) __asm__("FUN_00449784");

SdsEventHandleRecordCandidate *__cdecl get_variable_handle(unsigned int event_index)
{
    if (event_index >= variable_ordinal_count) {
        ccm_template_error(str_get_variable_handle);
        return NULL;
    }
    return get_handle(&variable_handle_chunks, event_index);
}
