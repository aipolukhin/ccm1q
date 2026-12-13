#include "compiler_abi.h"

extern int current_block;
extern SdsBasicBlock *unit_block;
int genblk(SdsBasicBlock *first_block);
int init_generation(struct SdsBasicBlock *);
int flush_unit_block(void)
{
  if ( (SdsBasicBlock *)current_block != unit_block )
    return 0;
  genblk(unit_block);
  init_generation(unit_block);
  return 1;
}
