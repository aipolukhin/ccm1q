#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_object_reference_pool;
SdsSourceRelatedRecord **__cdecl allocate_related_record(SdsSourceRelatedRecord **output);

SdsSourceRelatedRecord **__cdecl allocate_related_record(SdsSourceRelatedRecord **output)
{
  *output = (SdsSourceRelatedRecord *)bufd_ptrs(ccm1q_ref_object_reference_pool, 24);
  (*output)->record_index = -1;
  (*output)->is_free = 1;
  return output;
}
