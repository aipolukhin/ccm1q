/* 00442f6d is_code_action (READ: action kind 1..4 (expression, temporary load, parameter load, asm)) */
#include "ccm1q_raw.h"
BOOL __cdecl is_code_action(int action_address) __asm__("FUN_00442f6d");

BOOL __cdecl is_code_action(int action_address)
{
  const SdsCompilerActionCandidate *action = (const SdsCompilerActionCandidate *)action_address;
  return action->kind_15 >= 1 && action->kind_15 <= 4;
}
