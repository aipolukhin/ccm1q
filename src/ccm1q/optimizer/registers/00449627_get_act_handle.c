/* 00449627 get_act_handle (BINARY_TAG: string get_act_handle) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_act_handle[] __asm__("s_get_act_handle_004a725c");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern SdsEventHandleRecordCandidate *__cdecl get_handle(SdsEventHandleChunkCandidate **table, unsigned int event_index) __asm__("FUN_00449542");
extern SdsEventHandleChunkCandidate *ccm1q_ref_004b8608 __asm__("DAT_004b8608");
SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");

SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index)
{
  if ( statement_count <= event_index )
    ccm_template_error(str_get_act_handle);
  return get_handle(&ccm1q_ref_004b8608, event_index);
}
