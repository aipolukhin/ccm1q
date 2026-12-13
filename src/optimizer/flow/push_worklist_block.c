#include "compiler_abi.h"
SdsSourceFlowBlock *__cdecl push_worklist_block(SdsSourceFlowBlock *head, SdsSourceFlowBlock *block);

SdsSourceFlowBlock *__cdecl push_worklist_block(SdsSourceFlowBlock *head, SdsSourceFlowBlock *block)
{
  block->flags |= 0x2000u;
  block->worklist_next = head;
  return block;
}
