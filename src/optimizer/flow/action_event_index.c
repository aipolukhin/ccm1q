#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_too_many_actions[];
extern unsigned int statement_count;
int append_index_entry(unsigned int *, int);
extern SdsEventHandleChunk *action_handle_chunks;
unsigned int action_event_index(int action_handle_address)
{
  const SdsSourceStatement *statement = (const SdsSourceStatement *)action_handle_address;
  if ( statement->statement_index != (unsigned int)-1 )
    return statement->statement_index;
  if ( statement_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_actions);
  append_index_entry((unsigned int *)&action_handle_chunks, action_handle_address);
  return statement_count++;
}
