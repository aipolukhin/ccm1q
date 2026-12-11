/* 004497c1 definition_index (READ: a definition record's index or the next with it appended) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_too_many_definitions[] __asm__("s_too_many_definitions_004a72a0");
extern unsigned int definition_count __asm__("DAT_004bd644");
extern int __cdecl append_index_entry(_DWORD *, int) __asm__("FUN_00449413");
extern SdsEventHandleChunkCandidate *ccm1q_ref_004b85e8 __asm__("DAT_004b85e8");
unsigned int __cdecl definition_index(SdsSourceRelatedRecordCandidate *record) __asm__("FUN_004497c1");

unsigned int __cdecl definition_index(SdsSourceRelatedRecordCandidate *record)
{
  if ( record->record_index_04 != -1 )
    return record->record_index_04;
  if ( definition_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_definitions);
  append_index_entry(&ccm1q_ref_004b85e8, (int)record);
  return definition_count++;
}
