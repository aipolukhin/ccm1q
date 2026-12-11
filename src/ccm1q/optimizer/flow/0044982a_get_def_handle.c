/* 0044982a get_def_handle (BINARY_TAG: string get_def_handle) */
/* IDA 0044982a. A nonzero low byte of +0x14 leads this lookup through its follow-up path. The definition scan
 * uses the same byte as its continuation test. */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_def_handle[] __asm__("s_get_def_handle_004a72b8");
extern unsigned int definition_count __asm__("DAT_004bd644");
extern SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");
extern SdsEventHandleChunkCandidate *definition_handle_table __asm__("DAT_004b85e8");
SdsEventHandleRecordCandidate *__cdecl get_def_handle(unsigned int event_index) __asm__("FUN_0044982a");

SdsEventHandleRecordCandidate *__cdecl get_def_handle(unsigned int event_index)
{
  SdsEventHandleRecordCandidate *definition_handle; // [esp+Ch] [ebp-4h]

  if ( event_index >= definition_count )
    ccm_template_error(str_get_def_handle);
  definition_handle = get_handle(&definition_handle_table, event_index);
  if ( definition_handle && LOBYTE(definition_handle->unknown_14) )
    return nullptr;
  return definition_handle;
}
