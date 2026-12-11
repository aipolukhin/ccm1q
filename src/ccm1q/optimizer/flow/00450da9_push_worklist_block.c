/* 00450da9 push_worklist_block (READ: a block flagged 0x2000 linked to the worklist head (+0x84)) */
#include "ccm1q_raw.h"
SdsSourceFlowBlockCandidate *__cdecl push_worklist_block(SdsSourceFlowBlockCandidate *head, SdsSourceFlowBlockCandidate *block) __asm__("FUN_00450da9");

SdsSourceFlowBlockCandidate *__cdecl push_worklist_block(SdsSourceFlowBlockCandidate *head, SdsSourceFlowBlockCandidate *block)
{
  block->flags_04 |= 0x2000u;
  block->worklist_next_84 = head;
  return block;
}
