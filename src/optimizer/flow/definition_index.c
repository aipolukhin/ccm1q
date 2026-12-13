#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_too_many_definitions[];
extern unsigned int definition_count;
extern int __cdecl append_index_entry(unsigned int *, int);
extern SdsEventHandleChunk *ccm1q_ref_definition_handle_table_storage;
unsigned int __cdecl definition_index(SdsSourceRelatedRecord *record);

unsigned int __cdecl definition_index(SdsSourceRelatedRecord *record)
{
  if ( record->record_index != -1 )
    return record->record_index;
  if ( definition_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_definitions);
  append_index_entry(&ccm1q_ref_definition_handle_table_storage, (int)record);
  return definition_count++;
}
