#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_too_many_definitions[];
extern unsigned int definition_count;
unsigned int definition_index(SdsSourceRelatedRecord *record)
{
  if ( record->record_index != -1 )
    return record->record_index;
  if ( definition_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_definitions);
  append_index_entry(&definition_handle_table, record);
  return definition_count++;
}
