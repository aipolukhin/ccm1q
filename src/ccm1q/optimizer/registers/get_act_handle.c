#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_get_act_handle[];
extern unsigned int statement_count;
extern SdsEventHandleRecord *__cdecl get_handle(SdsEventHandleChunk **table, unsigned int event_index);
extern SdsEventHandleChunk *ccm1q_ref_words;
SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);

SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index)
{
  if ( statement_count <= event_index )
    ccm_template_error(str_get_act_handle);
  return get_handle(&ccm1q_ref_words, event_index);
}
