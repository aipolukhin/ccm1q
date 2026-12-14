#include "compiler_abi.h"

int add_predecessors(int block, int delta)
{
  SdsBasicBlock *target = (SdsBasicBlock *)block;
  target->incoming_branches += delta;
  return target->incoming_branches;
}
