/* 00442f17 no_code_after (READ: no action of kinds 1..4 from the action on) */
#include "ccm1q_raw.h"
extern BOOL __cdecl is_code_action(int action_address) __asm__("FUN_00442f6d");
BOOL __cdecl no_code_after(_DWORD *action_words) __asm__("FUN_00442f17");

BOOL __cdecl no_code_after(_DWORD *action_words)
{
  const SdsCompilerActionCandidate *action = (const SdsCompilerActionCandidate *)action_words;
  while ( action && !is_code_action((int)action) )
    action = action->next;
  return action == nullptr;
}
