#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_object_reference_pool;
SdsSourceRewriteUse **__cdecl allocate_rewrite_use(SdsSourceRewriteUse **output);

SdsSourceRewriteUse **__cdecl allocate_rewrite_use(SdsSourceRewriteUse **output)
{
  *output = (SdsSourceRewriteUse *)bufd_ptrs(ccm1q_ref_object_reference_pool, 40);
  return output;
}
