#include "compiler_abi.h"
#include "assembly_output.h"
#include "flow_blocks.h"

extern SdsBasicBlock *unit_block;
int flush_unit_block(void)
{
  if ( (SdsBasicBlock *)current_block != unit_block )
    return 0;
  emit_flow_blocks(unit_block);
  init_generation(unit_block);
  return 1;
}
