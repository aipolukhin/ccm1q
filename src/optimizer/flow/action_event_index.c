#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_too_many_actions[];
extern unsigned int statement_count;
int append_index_entry(unsigned int *, int);
extern SdsEventHandleChunk *action_handle_chunks;
unsigned int action_event_index(int action_handle_address)
{
  if ( *(unsigned int *)(action_handle_address + 24) != -1 )
    return *(unsigned int *)(action_handle_address + 24);
  if ( statement_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_actions);
  append_index_entry(&action_handle_chunks, action_handle_address);
  return statement_count++;
}
