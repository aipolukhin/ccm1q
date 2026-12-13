#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_too_many_actions[];
extern unsigned int statement_count;
extern int __cdecl append_index_entry(unsigned int *, int);
extern SdsEventHandleChunk *statement_handle_table;
unsigned int __cdecl action_event_index(int action_handle_address);

unsigned int __cdecl action_event_index(int action_handle_address)
{
  if ( *(unsigned int *)(action_handle_address + 24) != -1 )
    return *(unsigned int *)(action_handle_address + 24);
  if ( statement_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_actions);
  append_index_entry(&statement_handle_table, action_handle_address);
  return statement_count++;
}
