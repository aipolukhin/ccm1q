#include "compiler_abi.h"
extern unsigned int bufd_ptrs(void *, int);
extern void *ccm1q_ref_object_reference_pool;
SdsSourceRewriteUse **allocate_rewrite_use(SdsSourceRewriteUse **output)
{
  *output = (SdsSourceRewriteUse *)bufd_ptrs(ccm1q_ref_object_reference_pool, 40);
  return output;
}
