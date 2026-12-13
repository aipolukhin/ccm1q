#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *object_reference_pool;
SdsSourceRelatedRecord **allocate_related_record(SdsSourceRelatedRecord **output)
{
  *output = (SdsSourceRelatedRecord *)bufd_ptrs(object_reference_pool, 24);
  (*output)->record_index = -1;
  (*output)->is_free = 1;
  return output;
}
