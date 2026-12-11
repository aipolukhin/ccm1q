/* 0040a487 block_has_label_action (READ: a block whose action list (+0x10, by word 0) holds a label action (kind 5 at +0x15)) */
#include "ccm1q_raw.h"
BOOL __cdecl block_has_label_action(int block_address) __asm__("FUN_0040a487");

BOOL __cdecl block_has_label_action(int block_address)
{
  SdsCompilerBlockCandidate *block = (SdsCompilerBlockCandidate *)block_address;
  SdsCompilerActionCandidate *action;

  for ( action = block->action_list_10; action && action->kind_15 != 5; action = action->next )
    ;
  return action != nullptr;
}
