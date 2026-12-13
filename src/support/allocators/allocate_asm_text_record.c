#include "compiler_abi.h"
#include "inline_assembly.h"
#include "memory_options.h"

extern SdsVirtualPool *action_part_pool;

SdsAsmTextRecord *allocate_asm_text_record(void)
{
  return (SdsAsmTextRecord *)bufd_ptrs(action_part_pool, sizeof(SdsAsmTextRecord));
}
