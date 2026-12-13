#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_get_act_handle[];
extern unsigned int statement_count;
SdsEventHandleRecord *get_handle(SdsEventHandleChunk **table, unsigned int event_index);
extern SdsEventHandleChunk *action_handle_chunks;
SdsEventHandleRecord *get_act_handle(unsigned int event_index)
{
  if ( statement_count <= event_index )
    ccm_template_error(str_get_act_handle);
  return get_handle(&action_handle_chunks, event_index);
}
