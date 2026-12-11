/* 00449542 get_handle (BINARY_TAG: string get_handle) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_handle[] __asm__("s_get_handle_004a723c");
SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");

SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index)
{
  SdsEventHandleChunkCandidate *chunk; // [esp+Ch] [ebp-4h]

  for ( chunk = *table; chunk && chunk->count <= event_index; chunk = chunk->next )
    event_index -= chunk->count;
  if ( !chunk )
    ccm_template_error(str_get_handle);
  return *(&chunk->first_entry + event_index);
}
