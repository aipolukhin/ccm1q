#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *object_reference_pool;
SdsSourceRewriteUse **allocate_rewrite_use(SdsSourceRewriteUse **output)
{
  *output = (SdsSourceRewriteUse *)bufd_ptrs(object_reference_pool, 40);
  return output;
}
