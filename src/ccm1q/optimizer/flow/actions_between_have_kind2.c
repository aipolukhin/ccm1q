#include "compiler_abi.h"
#include "ir_action_codes.h"
int __cdecl actions_between_have_kind2(int start_handle_address, int end_handle_address);

int __cdecl actions_between_have_kind2(int start_handle_address, int end_handle_address)
{
  const SdsEventHandleRecord *start_handle = (const SdsEventHandleRecord *)start_handle_address;
  const SdsEventHandleRecord *end_handle = (const SdsEventHandleRecord *)end_handle_address;
  const SdsAction *action;

  /* The first slot supplies an action. The end slot itself is the sentinel. */
  for ( action = *start_handle->action_boundary;
        action != (const SdsAction *)end_handle->action_boundary;
        action = action->next )
  {
    if ( action->kind == SDS_ACTION_BIND_TEMPORARY )
      return 1;
  }
  return 0;
}
