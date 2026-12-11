/* 00449506 resolves a block ordinal through the shared handle-table lookup. */
#include "ccm1q_raw.h"

extern unsigned int block_ordinal_count __asm__("DAT_004bd65c");
extern SdsEventHandleChunkCandidate *block_handle_chunks __asm__("DAT_004b85f0");
extern char str_bad_block_index[] __asm__("s_bad_blk_index_004a722c");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");
SdsEventHandleRecordCandidate *__cdecl get_block_handle(unsigned int event_index) __asm__("FUN_00449506");

SdsEventHandleRecordCandidate *__cdecl get_block_handle(unsigned int event_index)
{
    if (event_index >= block_ordinal_count) {
        ccm_template_error(str_bad_block_index);
        return NULL;
    }
    return get_handle(&block_handle_chunks, event_index);
}
