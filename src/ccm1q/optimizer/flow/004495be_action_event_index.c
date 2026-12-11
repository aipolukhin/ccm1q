/* 004495be action_event_index (READ: an action handle's event or the next with it appended) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_too_many_actions[] __asm__("s_too_many_actions_004a7248");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern int __cdecl append_index_entry(_DWORD *, int) __asm__("FUN_00449413");
extern SdsEventHandleChunkCandidate *statement_handle_table __asm__("DAT_004b8608");
unsigned int __cdecl action_event_index(int action_handle_address) __asm__("FUN_004495be");

unsigned int __cdecl action_event_index(int action_handle_address)
{
  if ( *(_DWORD *)(action_handle_address + 24) != -1 )
    return *(_DWORD *)(action_handle_address + 24);
  if ( statement_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_actions);
  append_index_entry(&statement_handle_table, action_handle_address);
  return statement_count++;
}
