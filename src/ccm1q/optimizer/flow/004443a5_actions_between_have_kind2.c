/* 004443a5 actions_between_have_kind2 (READ: an action of kind 2 between two handles' boundary slots) */
#include "ccm1q_raw.h"
int __cdecl actions_between_have_kind2(int start_handle_address, int end_handle_address) __asm__("FUN_004443a5");

int __cdecl actions_between_have_kind2(int start_handle_address, int end_handle_address)
{
  const SdsEventHandleRecordCandidate *start_handle = (const SdsEventHandleRecordCandidate *)start_handle_address;
  const SdsEventHandleRecordCandidate *end_handle = (const SdsEventHandleRecordCandidate *)end_handle_address;
  const SdsCompilerActionCandidate *action;

  /* The first slot supplies an action. The end slot itself is the sentinel. */
  for ( action = *start_handle->action_boundary_slot_10;
        action != (const SdsCompilerActionCandidate *)end_handle->action_boundary_slot_10;
        action = action->next )
  {
    if ( action->kind_15 == 2 )
      return 1;
  }
  return 0;
}
