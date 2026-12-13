#include "compiler_abi.h"
#include "tail_merging.h"

void record_tail_match(const SdsTailMatch *extent)
{
  SdsTailMergeGroup *group = tail_match_group(extent->second.block);
  SdsTailMatch *match = allocate_tail_match();
  *match = *extent;
  insert_tail_match(group, match);
}
