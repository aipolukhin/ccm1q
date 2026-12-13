/* The definition table holds related source records.
 * A nonzero free marker at +0x14 excludes the record from lookup. */
#include "compiler_abi.h"
extern int ccm_template_error(char *Source);
extern char str_get_def_handle[];
extern unsigned int definition_count;
extern SdsEventHandleRecord *get_handle(SdsEventHandleChunk **table, unsigned int event_index);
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
