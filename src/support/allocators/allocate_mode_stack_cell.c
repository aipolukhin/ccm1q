#include "compiler_abi.h"
#include "frontend_scope.h"
#include "memory_options.h"

extern SdsVirtualPool *saved_token_pool;

SdsFunctionModeFrame **allocate_mode_stack_cell(SdsFunctionModeFrame **allocation)
{
  *allocation = (SdsFunctionModeFrame *)bufd_ptrs(saved_token_pool, sizeof(**allocation));
  return allocation;
}
