/* Look up a live definition record. */
#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_get_def_handle[];
extern unsigned int definition_count;
SdsEventHandleRecord *get_handle(SdsEventHandleChunk **table, unsigned int event_index);
extern SdsEventHandleChunk *definition_handle_table;
SdsSourceRelatedRecord *get_def_handle(unsigned int event_index)
{
  SdsSourceRelatedRecord *definition;

  if ( event_index >= definition_count )
    ccm_template_error(str_get_def_handle);
  definition = (SdsSourceRelatedRecord *)get_handle(&definition_handle_table, event_index);
  if ( definition && definition->is_free )
    return 0;
  return definition;
}
