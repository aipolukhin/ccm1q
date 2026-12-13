#include "compiler_abi.h"
extern int current_block;
extern SdsBasicBlock *unit_block;
extern int __cdecl genblk(SdsBasicBlock *first_block);
extern int __cdecl init_generation(struct SdsBasicBlock *);
int flush_unit_block();

int flush_unit_block()
{
  if ( (SdsBasicBlock *)current_block != unit_block )
    return 0;
  genblk(unit_block);
  init_generation(unit_block);
  return 1;
}
